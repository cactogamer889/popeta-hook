#pragma once

// used: utlthash
#include "../datatypes/utlthash.h"
// used: utlvector
#include "../datatypes/utlvector.h"
// used: callvfunc
#include "../../utilities/memory.h"

#define SCHEMASYSTEM_TYPE_SCOPES_OFFSET 0x188

using SchemaString_t = const char*;
struct SchemaMetadataEntryData_t;

class CSchemaSystemTypeScope;
class CSchemaType;

class CSchemaField;

// Live binding layout (pre-edicao Popeta — schema.cpp walks pFields/uNumFields).
// NOT the leerware szBinaryName layout (leerware FindDeclaredClass returns binding2; live ptr here has fields).
struct CSchemaClassBinding
{
	MEM_PAD(0x8); // 0x0000 vtable-ish
	const char* szName; // 0x0008
	const char* szModuleName; // 0x0010
	MEM_PAD(0x8); // 0x0018
	std::uint32_t uSize; // 0x0020
	std::uint16_t uNumFields; // 0x0024
	MEM_PAD(0x2); // 0x0026
	std::uint16_t uStaticSize; // 0x0028
	std::uint16_t uMetadataSize; // 0x002A
	MEM_PAD(0x4); // 0x002C
	CSchemaField* pFields; // 0x0030
};

class CSchemaType
{
public:
	bool GetSizes(int* pOutSize, uint8_t* unkPtr)
	{
		return MEM::CallVFunc<bool, 3U>(this, pOutSize, unkPtr);
	}

public:
	void* pVtable; // 0x0000
	const char* szName; // 0x0008

	CSchemaSystemTypeScope* pSystemTypeScope; // 0x0010
	uint8_t nTypeCategory; // ETypeCategory 0x0018
	uint8_t nAatomicCategory; // EAtomicCategory 0x0019
};

struct SchemaClassFieldData_t
{
	SchemaString_t szName; // 0x0000
	CSchemaType* pSchemaType; // 0x0008
	std::uint32_t nSingleInheritanceOffset; // 0x0010
	std::int32_t nMetadataSize; // 0x0014
	SchemaMetadataEntryData_t* pMetaData; // 0x0018
};

struct SchemaClassInfoData_t;

struct SchemaBaseClassInfoData_t
{
	int32_t nOffset;
	SchemaClassInfoData_t* pClass;
};

struct SchemaClassInfoData_t
{
private:
	void* pVtable; // 0x0000
public:
	const char* szName; // 0x0008
	// live layout (cs2-universal-offsets schema_class_info_data.rs)
	const char* szBinaryName; // 0x0010
	const char* szModuleName; // 0x0018
	int m_nSize; // 0x0020
	std::int16_t nFieldSize; // 0x0024 (field_count)
	std::int16_t nStaticSize; // 0x0026
	char pad2[0x2]; // 0x0028
	std::uint8_t nAlignOf; // 0x002A
	std::uint8_t nBaseClassesCount; // 0x002B (has_base_class slot; count real via pBaseClasses chain)
	std::int16_t nTotalClassSize; // 0x002C
	std::int16_t nDerivedClassSize; // 0x002E
	SchemaClassFieldData_t* pFields; // 0x0030
	char pad3[0x8]; // 0x0038
	SchemaBaseClassInfoData_t* pBaseClasses; // 0x0040
	char pad4[0x20]; // 0x0048..0x0067

	bool InheritsFrom(SchemaClassInfoData_t* pClassInfo)
	{
		if (pClassInfo == this && pClassInfo != nullptr)
			return true;
		else if (pBaseClasses == nullptr || pClassInfo == nullptr)
			return false;

		for (int i = 0; i < nBaseClassesCount; i++)
		{
			auto& baseClass = pBaseClasses[i];
			if (baseClass.pClass->InheritsFrom(pClassInfo))
				return true;
		}

		return false;
	}
};

struct SchemaEnumeratorInfoData_t
{
	SchemaString_t szName;

	union
	{
		unsigned char value_char;
		unsigned short value_short;
		unsigned int value_int;
		unsigned long long value;
	};

	MEM_PAD(0x10); // 0x0010
};

class CSchemaEnumInfo
{
public:
	SchemaEnumeratorInfoData_t enumInfoData;
};

class CSchemaEnumBinding
{
public:
	virtual const char* GetBindingName() = 0;
	virtual CSchemaClassBinding* AsClassBinding() = 0;
	virtual CSchemaEnumBinding* AsEnumBinding() = 0;
	virtual const char* GetBinaryName() = 0;
	virtual const char* GetProjectName() = 0;

public:
	char* szBindingName_; // 0x0008
	char* szDllName_; // 0x0010
	std::int8_t nAlign_; // 0x0018
	MEM_PAD(0x3); // 0x0019
	std::int16_t nSize_; // 0x001C
	std::int16_t nFlags_; // 0x001E
	SchemaEnumeratorInfoData_t* pEnumInfo_;
	MEM_PAD(0x8); // 0x0028
	CSchemaSystemTypeScope* pTypeScope_; // 0x0030
	MEM_PAD(0x8); // 0x0038
	std::int32_t unk1_; // 0x0040
};

// ---- Popeta pre-edicao additions (declared classes array path) ----
class CSchemaField {
public:
	const char* szName; // 0x0
	void* pType; // 0x8
	std::uint32_t uOffset; // 0x10
	std::uint32_t uMetadataSize; // 0x14
	void* pMetadata; // 0x18
};

class CSchemaClassInfo : public SchemaClassInfoData_t {
public:
	std::uint16_t GetFieldsSize() { return static_cast<std::uint16_t>(nFieldSize); }
	CSchemaField* GetFields() { return reinterpret_cast<CSchemaField*>(pFields); }
};

class CSchemaDeclaredClass {
public:
	MEM_PAD(0x8); // 0x0000
	const char* szName; // 0x0008
	const char* szModuleName; // 0x0010
	const char* szUnknownStr; // 0x0018
	CSchemaClassBinding* pClass; // 0x0020
};

struct CSchemaDeclaredClassEntry {
	std::uint64_t nHash[2]; // 0x0000
	CSchemaDeclaredClass* pDeclaredClass; // 0x0010
};

class CSchemaSystemTypeScope
{
public:
	CSchemaClassBinding* FindDeclaredClass(const char* szClassName)
	{
		// live vfunc2 returns binding pointer in rax (schema.cpp LookupDirect); void-out version below reuses same slot
		return MEM::CallVFunc<CSchemaClassBinding*, 2U>(this, szClassName);
	}

	void FindDeclaredClass(SchemaClassInfoData_t** pReturnClass, const char* szClassName)
	{
		// entity.h semantics: vfunc2(this,szClass) -> SchemaClassInfoData_t*; keep call shape, store result
		*pReturnClass = MEM::CallVFunc<SchemaClassInfoData_t*, 2U>(this, szClassName);
	}

	CSchemaType* FindSchemaTypeByName(const char* szName, std::uintptr_t* pSchema)
	{
		return MEM::CallVFunc<CSchemaType*, 4U>(this, szName, pSchema);
	}

	CSchemaType* FindTypeDeclaredClass(const char* szName)
	{
		return MEM::CallVFunc<CSchemaType*, 5U>(this, szName);
	}

	CSchemaType* FindTypeDeclaredEnum(const char* szName)
	{
		return MEM::CallVFunc<CSchemaType*, 6U>(this, szName);
	}

	CSchemaClassBinding* FindRawClassBinding(const char* szName)
	{
		return MEM::CallVFunc<CSchemaClassBinding*, 7U>(this, szName);
	}

public:
	void* pVtable; // 0x0000
	char szName[256U]; // 0x0008
	MEM_PAD(0x368); // 0x0108..0x46F
	std::uint16_t uNumDeclaredClasses; // 0x470
	MEM_PAD(0x6); // 0x472..0x477
	CSchemaDeclaredClassEntry* pDeclaredClasses; // 0x478
	MEM_PAD(0x110); // 0x480..0x58F
	CUtlTSHash<CSchemaClassBinding*, 256, unsigned int> hashClasses; // 0x590 (leerware 0x588, pad drift tolerado)
	MEM_PAD(0x2808);
	CUtlTSHash<CSchemaEnumBinding*, 256, unsigned int> hashEnumes;
};

class ISchemaSystem
{
public:
	CSchemaSystemTypeScope* FindTypeScopeForModule(const char* m_module_name)
	{
		return MEM::CallVFunc<CSchemaSystemTypeScope*, 13U>(this, m_module_name, nullptr);
	}

private:
	MEM_PAD(SCHEMASYSTEM_TYPE_SCOPES_OFFSET); // 0x0000
public:
	// table of type scopes
	CUtlVector<CSchemaSystemTypeScope*> vecTypeScopes; // SCHEMASYSTEM_TYPE_SCOPES_OFFSET
};
