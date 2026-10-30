#include "rhythia/WindowsProcess.hpp"
#include <windows.h>
#include <psapi.h>
#include <bcrypt.h>
#include <array>
#include <filesystem>
#include <vector>

namespace rhythia {
namespace {
class Handle {
public:
    explicit Handle(HANDLE value = nullptr) : value_(value) {}
    ~Handle() { if (value_ && value_ != INVALID_HANDLE_VALUE) CloseHandle(value_); }
    Handle(const Handle&) = delete;
    Handle& operator=(const Handle&) = delete;
    HANDLE get() const { return value_; }
private:
    HANDLE value_;
};
[[noreturn]] void win_error(const char* operation) {
    const auto code = GetLastError();
    throw Error(ErrorCode::process_access, std::string(operation) + " failed (Win32 " + std::to_string(code) + ")");
}
void crypto_check(NTSTATUS status) {
    if (status < 0) throw Error(ErrorCode::process_access, "SHA-256 provider failed");
}
std::string file_hash(const std::wstring& path) {
    Handle file(CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, nullptr));
    if (file.get() == INVALID_HANDLE_VALUE) win_error("Open executable");
    struct Algorithm {
        BCRYPT_ALG_HANDLE value{};
        ~Algorithm() { if (value) BCryptCloseAlgorithmProvider(value, 0); }
    } algorithm;
    crypto_check(BCryptOpenAlgorithmProvider(&algorithm.value, BCRYPT_SHA256_ALGORITHM, nullptr, 0));
    DWORD length{}, returned{};
    crypto_check(BCryptGetProperty(algorithm.value, BCRYPT_OBJECT_LENGTH,
        reinterpret_cast<PUCHAR>(&length), sizeof(length), &returned, 0));
    std::vector<UCHAR> object(length);
    struct Hash {
        BCRYPT_HASH_HANDLE value{};
        ~Hash() { if (value) BCryptDestroyHash(value); }
    } hash;
    crypto_check(BCryptCreateHash(algorithm.value, &hash.value, object.data(), length, nullptr, 0, 0));
    std::vector<UCHAR> buffer(1024 * 1024);
    for (;;) {
        DWORD got{};
        if (!ReadFile(file.get(), buffer.data(), static_cast<DWORD>(buffer.size()), &got, nullptr)) win_error("Read executable");
        if (!got) break;
        crypto_check(BCryptHashData(hash.value, buffer.data(), got, 0));
    }
    std::array<UCHAR, 32> digest{};
    crypto_check(BCryptFinishHash(hash.value, digest.data(), static_cast<ULONG>(digest.size()), 0));
    constexpr char hex[] = "0123456789abcdef";
    std::string result;
    for (const auto byte : digest) { result += hex[byte >> 4]; result += hex[byte & 15]; }
    return result;
}
}

struct WindowsProcess::Impl {
    Handle process;
    Address module_base{};
    std::string digest;
    explicit Impl(std::uint32_t pid) : process(OpenProcess(PROCESS_VM_READ | PROCESS_QUERY_INFORMATION, FALSE, pid)) {
        if (!process.get()) win_error("Open process for reading");
        HMODULE first{};
        DWORD needed{};
        if (!EnumProcessModulesEx(process.get(), &first, sizeof(first), &needed, LIST_MODULES_64BIT)) win_error("Find main module");
        if (needed < sizeof(first) || !first) throw Error(ErrorCode::process_access, "No x64 main module");
        std::vector<wchar_t> buffer(32768);
        const auto count = GetModuleFileNameExW(process.get(), first, buffer.data(), static_cast<DWORD>(buffer.size()));
        if (!count || count >= buffer.size()) win_error("Read module path");
        const std::wstring path(buffer.data(), count);
        if (_wcsicmp(std::filesystem::path(path).filename().c_str(), L"rhythia.exe") != 0)
            throw Error(ErrorCode::wrong_build, "Selected process is not rhythia.exe");
        MODULEINFO info{};
        if (!GetModuleInformation(process.get(), first, &info, sizeof(info))) win_error("Read module information");
        if (info.SizeOfImage != image_size) throw Error(ErrorCode::wrong_build, "Unsupported module size");
        digest = file_hash(path);
        if (digest != exe_sha256) throw Error(ErrorCode::wrong_build, "Unsupported executable SHA-256");
        module_base = reinterpret_cast<Address>(info.lpBaseOfDll);
    }
};

WindowsProcess::WindowsProcess(std::uint32_t pid) : impl_(std::make_unique<Impl>(pid)) {}
WindowsProcess::~WindowsProcess() = default;
Address WindowsProcess::base() const noexcept { return impl_->module_base; }
std::string_view WindowsProcess::sha256() const noexcept { return impl_->digest; }
void WindowsProcess::read(Address address, void* destination, std::size_t bytes) const {
    constexpr Address upper = 0x0000800000000000;
    if (address < 0x10000 || address >= upper || bytes > upper - address || bytes > 64 * 1024 * 1024)
        throw Error(ErrorCode::invalid_pointer, "Invalid process read range");
    if (!bytes) return;
    SIZE_T got{};
    if (!ReadProcessMemory(impl_->process.get(), reinterpret_cast<LPCVOID>(address), destination, bytes, &got) || got != bytes) {
        const auto code = GetLastError();
        throw Error(ErrorCode::read_failed, "Process memory read failed (Win32 " + std::to_string(code) + ")");
    }
}

}
