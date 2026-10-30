#pragma once
#include "Client.hpp"
#include <memory>

namespace rhythia {

class WindowsProcess final : public Memory {
public:
    explicit WindowsProcess(std::uint32_t pid);
    ~WindowsProcess() override;
    WindowsProcess(const WindowsProcess&) = delete;
    WindowsProcess& operator=(const WindowsProcess&) = delete;
    Address base() const noexcept override;
    std::string_view sha256() const noexcept override;
    void read(Address address, void* destination, std::size_t bytes) const override;
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}
