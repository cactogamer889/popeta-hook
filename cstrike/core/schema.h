#pragma once

#include <cstdint>
#include <vector>
#include "../common.h"
#include "../utilities/fnv1a.h"

struct SchemaData_t
{
	FNV1A_t uHashedFieldName = 0x0ULL;
	std::uint32_t uOffset = 0U;
};

inline std::vector<SchemaData_t> g_SchemaData;

#define SCHEMA_ADD_FIELD_OFFSET(TYPE, NAME, FIELD, EXTRA_OFFSET)                          \
	[[nodiscard]] __forceinline TYPE& NAME(int nIndex = 0) const                           \
	{                                                                                       \
		static const std::uint32_t uOffset = SCHEMA::GetOffset(FNV1A::HashConst(FIELD), FIELD) + static_cast<std::uint32_t>(EXTRA_OFFSET); \
		return *reinterpret_cast<TYPE*>(reinterpret_cast<std::uintptr_t>(this) + uOffset + (nIndex * sizeof(TYPE))); \
	}

#define SCHEMA_ADD_FIELD(TYPE, NAME, FIELD)                                                \
	[[nodiscard]] __forceinline TYPE& NAME(int nIndex = 0)                                 \
	{                                                                                       \
		static const std::uint32_t uOffset = SCHEMA::GetOffset(FNV1A::HashConst(FIELD), FIELD); \
		return *reinterpret_cast<TYPE*>(reinterpret_cast<std::uintptr_t>(this) + uOffset + (nIndex * sizeof(TYPE))); \
	}

#define SCHEMA_ADD_PFIELD(TYPE, NAME, FIELD)                                               \
	[[nodiscard]] __forceinline TYPE* NAME()                                               \
	{                                                                                       \
		static const std::uint32_t uOffset = SCHEMA::GetOffset(FNV1A::HashConst(FIELD), FIELD); \
		return reinterpret_cast<TYPE*>(reinterpret_cast<std::uintptr_t>(this) + uOffset);   \
	}

#define SCHEMA_ADD_OFFSET(TYPE, NAME, OFFSET)                                              \
	[[nodiscard]] __forceinline TYPE& NAME()                                              \
	{                                                                                       \
		static const std::uint32_t uOffset = OFFSET;                                       \
		return *reinterpret_cast<TYPE*>(reinterpret_cast<std::uintptr_t>(this) + uOffset);   \
	}

#define SCHEMA_ADD_POFFSET(TYPE, NAME, OFFSET)                                             \
	[[nodiscard]] __forceinline TYPE* NAME()                                               \
	{                                                                                       \
		const static std::uint32_t uOffset = OFFSET;                                       \
		return reinterpret_cast<TYPE*>(reinterpret_cast<std::uintptr_t>(this) + uOffset);   \
	}

namespace SCHEMA
{
	bool Setup(const wchar_t* wszFileName, const char* szModuleName);
	[[nodiscard]] std::uint32_t GetOffset(const FNV1A_t uHashedFieldName);
	[[nodiscard]] std::uint32_t GetOffset(const FNV1A_t uHashedFieldName, const char* szName);
	[[nodiscard]] std::uint32_t GetForeignOffset(const char* szModulenName, const FNV1A_t uHashedClassName, const FNV1A_t uHashedFieldName);
}
