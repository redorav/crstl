#pragma once

#include "crstl/config.h"

#include "crstl/config_fwd.h"

#include "crstl/crstldef.h"

#if crstl_has_builtin(__builtin_wcslen) || (defined(CRSTL_MSVC_VERSION) && CRSTL_MSVC_VERSION >= CRSTL_MSVC_2019_168)
#define CRSTL_BUILTIN_WCSLEN
#endif

#if crstl_has_builtin(__builtin_strlen) || (defined(CRSTL_MSVC_VERSION) && CRSTL_MSVC_VERSION >= CRSTL_MSVC_2019_168)
#define CRSTL_BUILTIN_STRLEN
#endif

extern "C"
{
#if !defined(CRSTL_BUILTIN_STRLEN)
	size_t strlen(const char* str);
#endif

#if !defined(CRSTL_BUILTIN_WCSLEN)
	crstl_dllimport size_t wcslen(const wchar_t* str) crstl_linux_wthrow;
#endif
}

crstl_module_export namespace crstl
{
#if defined(CRSTL_BUILTIN_STRLEN)
	inline crstl_constexpr size_t string_length(const char* str) crstl_noexcept
	{
		return __builtin_strlen(str);
	}
#else
	inline size_t string_length(const char* str) crstl_noexcept
	{
		return strlen(str);
	}
#endif

#if defined(CRSTL_BUILTIN_WCSLEN)
	inline crstl_constexpr size_t string_length(const wchar_t* str) crstl_noexcept
	{
		return __builtin_wcslen(str);
	}
#else
	inline size_t string_length(const wchar_t* str) crstl_noexcept
	{
		return wcslen(str);
	}
#endif

	inline size_t string_length(const char8_t* str) crstl_noexcept
	{
		return string_length((const char*)str);
	}
};
