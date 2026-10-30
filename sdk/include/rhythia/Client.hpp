#pragma once
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace rhythia {

using Address = std::uint64_t;
inline constexpr std::string_view steam_build = "26184811";
inline constexpr std::string_view exe_sha256 =
    "6dff318cd3afd3ccfcaf659f1c142e3182fab5ad72d38ed152333a3a6621ac6a";
inline constexpr std::uint32_t image_size = 0x0FF78000;

enum class ErrorCode {
    process_access, read_failed, wrong_build, invalid_pointer,
    unavailable, invalid_data, not_paused, changed_during_read
};

class Error : public std::runtime_error {
public:
    Error(ErrorCode code, const std::string& message) : std::runtime_error(message), code_(code) {}
    ErrorCode code() const noexcept { return code_; }
private:
    ErrorCode code_;
};

class Memory {
public:
    virtual ~Memory() = default;
    virtual Address base() const noexcept = 0;
    virtual std::string_view sha256() const noexcept = 0;
    // Must fill every byte or throw. The memory provider must outlive Client.
    virtual void read(Address address, void* destination, std::size_t bytes) const = 0;
};

struct Vec2 { float x{}, y{}; };
struct Note { std::int32_t time_ms{}; float x{}, y{}; };
struct CursorState {
    Vec2 position;
    float sensitivity{}, bounds_scale{};
    std::int32_t mode{};
    bool inverted{};
};
struct ClockFields {
    double duration{}, origin{}, position{}, rate{}, running_rate{}, cap{};
    std::int64_t anchor{};
    bool interpolation_blocked{}, interpolation_enabled{};
};
struct TimingFields {
    std::int32_t global_offset{}, map_offset{}, song_offset{}, mode{};
};
struct CorrectionFields { float fallback{}, constant{}, origin{}, factor{}, unit{}; };
struct Snapshot {
    std::u16string title;
    std::vector<Note> notes;
    std::vector<Vec2> world_positions;
    CursorState cursor;
    ClockFields clock;
    TimingFields timing;
    CorrectionFields correction;
    float speed{}, speed_scale{}, hit_radius{};
    bool paused{}, scale_speed{}, replay{}, spin_modifier{};
    std::int32_t list_version{};
};

class Client {
public:
    explicit Client(const Memory& memory);
    // This release supports paused-map inspection only. No cursor control or clock extrapolation.
    Snapshot snapshot() const;
private:
    const Memory& memory_;
    void copy(Address address, void* destination, std::size_t bytes) const;
    template<class T> T scalar(Address address) const {
        T value{};
        copy(address, &value, sizeof(value));
        return value;
    }
    Address pointer(Address address) const;
    Address typed(Address address, Address type_rva) const;
    void validate_build() const;
};

}
