#pragma once

#include "crstl/config.h"

#include "crstl/bit.h"

#include "crstl/crstldef.h"

#if defined(CRSTL_MODULE_DECLARATION)
import <float.h>;
#else
#include "float.h"
#endif


// crstl::numeric_limits
//
// Minimal replacement for std::numeric_limits
//
// We include the minimum necessary data for each type. For example, infinity or NaNs don't make sense for integers, and will be compile errors

namespace crstl
{
	template<typename T> struct numeric_limits;

	// Account for const, volatile and const volatile
	template<typename T> struct numeric_limits<const T> : public numeric_limits<T> {};
	template<typename T> struct numeric_limits<volatile T> : public numeric_limits<T> {};
	template<typename T> struct numeric_limits<const volatile T> : public numeric_limits<T> {};

	template<>
	struct numeric_limits<uint8_t>
	{
		crstl_nodiscard static crstl_constexpr uint8_t min() crstl_noexcept { return 0; }
		crstl_nodiscard static crstl_constexpr uint8_t max() crstl_noexcept { return UINT8_MAX; }
	};

	template<>
	struct numeric_limits<uint16_t>
	{
		crstl_nodiscard static crstl_constexpr uint16_t min() crstl_noexcept { return 0; }
		crstl_nodiscard static crstl_constexpr uint16_t max() crstl_noexcept { return UINT16_MAX; }
	};

	template<>
	struct numeric_limits<uint32_t>
	{
		crstl_nodiscard static crstl_constexpr uint32_t min() crstl_noexcept { return 0; }
		crstl_nodiscard static crstl_constexpr uint32_t max() crstl_noexcept { return UINT32_MAX; }
	};

	template<>
	struct numeric_limits<uint64_t>
	{
		crstl_nodiscard static crstl_constexpr uint64_t min() crstl_noexcept { return 0; }
		crstl_nodiscard static crstl_constexpr uint64_t max() crstl_noexcept { return UINT64_MAX; }
	};

	template<>
	struct numeric_limits<int8_t>
	{
		crstl_nodiscard static crstl_constexpr int8_t min() crstl_noexcept { return INT8_MIN; }
		crstl_nodiscard static crstl_constexpr int8_t max() crstl_noexcept { return INT8_MAX; }
	};

	template<>
	struct numeric_limits<int16_t>
	{
		crstl_nodiscard static crstl_constexpr int16_t min() crstl_noexcept { return INT16_MIN; }
		crstl_nodiscard static crstl_constexpr int16_t max() crstl_noexcept { return INT16_MAX; }
	};

	template<>
	struct numeric_limits<int32_t>
	{
		crstl_nodiscard static crstl_constexpr int32_t min() crstl_noexcept { return INT32_MIN; }
		crstl_nodiscard static crstl_constexpr int32_t max() crstl_noexcept { return INT32_MAX; }
	};

	template<>
	struct numeric_limits<int64_t>
	{
		crstl_nodiscard static crstl_constexpr int64_t min() crstl_noexcept { return INT64_MIN; }
		crstl_nodiscard static crstl_constexpr int64_t max() crstl_noexcept { return INT64_MAX; }
	};

	// The definition of min() and lowest() is confusing and has always been. However, to avoid further confusion we keep the standard names

	template<>
	struct numeric_limits<float>
	{
		crstl_nodiscard static crstl_constexpr float min()           crstl_noexcept { return FLT_MIN;      } // min normalized positive value
		crstl_nodiscard static crstl_constexpr float max()           crstl_noexcept { return FLT_MAX;      }  // max value
		crstl_nodiscard static crstl_constexpr float lowest()        crstl_noexcept { return -FLT_MAX;     } // negative max value
		crstl_nodiscard static crstl_constexpr float epsilon()       crstl_noexcept { return FLT_EPSILON;  } // smallest such that 1.0+epsilon != 1.0
		crstl_nodiscard static crstl_constexpr float round_error()   crstl_noexcept { return +0.5f;        }
		crstl_nodiscard static crstl_constexpr float denorm_min()    crstl_noexcept { return FLT_TRUE_MIN; }
		crstl_nodiscard static crstl_constexpr float infinity()      crstl_noexcept { return crstl::bit_cast<float>(0x7f800000); }
		crstl_nodiscard static crstl_constexpr float quiet_NaN()     crstl_noexcept { return crstl::bit_cast<float>(0x7fc00000); }
		crstl_nodiscard static crstl_constexpr float signaling_NaN() crstl_noexcept { return crstl::bit_cast<float>(0x7f800001); } // Payload of 1
	};

	template<>
	struct numeric_limits<double>
	{
		crstl_nodiscard static crstl_constexpr double min()           crstl_noexcept { return DBL_MIN; } // min normalized positive value
		crstl_nodiscard static crstl_constexpr double max()           crstl_noexcept { return DBL_MAX; } // max value
		crstl_nodiscard static crstl_constexpr double lowest()        crstl_noexcept { return -DBL_MAX; }
		crstl_nodiscard static crstl_constexpr double epsilon()       crstl_noexcept { return DBL_EPSILON; } // smallest such that 1.0+epsilon != 1.0
		crstl_nodiscard static crstl_constexpr double round_error()   crstl_noexcept { return +0.5; }
		crstl_nodiscard static crstl_constexpr double denorm_min()    crstl_noexcept { return DBL_TRUE_MIN; }
		crstl_nodiscard static crstl_constexpr double infinity()      crstl_noexcept { return crstl::bit_cast<double>(0x7ff0000000000000); }
		crstl_nodiscard static crstl_constexpr double quiet_NaN()     crstl_noexcept { return crstl::bit_cast<double>(0x7ff4000000000000); }
		crstl_nodiscard static crstl_constexpr double signaling_NaN() crstl_noexcept { return crstl::bit_cast<double>(0x7ff0000000000001); }
	};
}