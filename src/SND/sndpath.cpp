#include "SND/sndcwavresdata.hpp"

#include <algorithm>
#include <filesystem>
#include <string>

using namespace usnd;

/* the sound data has '\\' between folders on every system */
static std::filesystem::path fn_oGetPath(const char *cz_Path)
{
    std::string o_Path(cz_Path);

    std::replace(o_Path.begin(), o_Path.end(), '\\', '/');
    return o_Path;
}

/* 0x004620B0 */
int usnd::FUN_004620B0(const char *czFrom, const char *czTo, char *czResult, unsigned int uiSize)
{
    std::string o_Path = fn_oGetPath(czTo).lexically_relative(fn_oGetPath(czFrom).parent_path()).string();

    return !o_Path.empty() && SDL_strlcpy(czResult, o_Path.c_str(), uiSize) < uiSize;
}

/* 0x00462110 */
int usnd::FUN_00462110(const char *czFrom, const char *czRelative, char *czResult, unsigned int uiSize)
{
    std::string o_Path = (fn_oGetPath(czFrom).parent_path() / fn_oGetPath(czRelative)).lexically_normal().string();

    return SDL_strlcpy(czResult, o_Path.c_str(), uiSize) < uiSize;
}
