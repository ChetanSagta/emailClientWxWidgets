#include <spdlog/spdlog.h>
#include <spdlog/fmt/fmt.h>
#include <wx/string.h>

#define WX_NO_UNSAFE_WXSTRING_CONV 

template <> struct fmt::formatter<wxString> : fmt::formatter<std::string> {
    auto format(const wxString& s, format_context& ctx) const {
        return fmt::formatter<std::string>::format(s.ToStdString(), ctx);
    }
};
