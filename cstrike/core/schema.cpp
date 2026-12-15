#include "schema.h"

#include "interfaces.h"
#include "../core.h"
#include "../sdk/interfaces/ischemasystem.h"
#include "../utilities/log.h"
#include "../utilities/crt.h"

#include <windows.h>
#include <cstring>
#include <cstdio>

static std::uint32_t LookupDirect(const char* szModuleName, const char* szClassName, const char* szFieldName)
{
	if (I::SchemaSystem == nullptr || szModuleName == nullptr || szClassName == nullptr || szFieldName == nullptr)
		return 0U;
	CSchemaSystemTypeScope* pScope = I::SchemaSystem->FindTypeScopeForModule(szModuleName);
	if (pScope == nullptr)
		return 0U;
	CSchemaClassBinding* pBinding = pScope->FindDeclaredClass(szClassName);
	if (pBinding == nullptr || pBinding->pFields == nullptr || pBinding->uNumFields <= 0 || pBinding->uNumFields > 10000)
		return 0U;
	for (int i = 0; i < pBinding->uNumFields; ++i)
	{
		CSchemaField* pField = &pBinding->pFields[i];
		if (pField == nullptr || pField->szName == nullptr)
			continue;
		if (CRT::StringCompare(szFieldName, pField->szName) == 0)
			return static_cast<std::uint32_t>(pField->uOffset);
	}
	return 0U;
}

static const char* kModules[] = {
	"client.dll", "engine2.dll", "schemasystem.dll", "localize.dll",
	"matchmaking.dll", "server.dll", "animationsystem.dll",
	"materialsystem2.dll", "particles.dll", "scenesystem.dll"
};

bool SCHEMA::Setup(const wchar_t* wszFileName, const char* /*szModuleName*/)
{
	g_SchemaData.clear();
	if (I::SchemaSystem == nullptr)
		return false;

	wchar_t wszDumpFilePath[MAX_PATH];
	if (!CORE::GetWorkingPath(wszDumpFilePath))
		CRT::StringCopy(wszDumpFilePath, wszFileName);
	else {
		CRT::StringCat(wszDumpFilePath, CS_XOR(L"\\"));
		CRT::StringCat(wszDumpFilePath, wszFileName);
	}

	FILE* fp = nullptr;
	_wfopen_s(&fp, wszDumpFilePath, L"w");
	if (fp) { std::fputs("class -> field | offset\n", fp); std::fputs("--------------------------------\n", fp); }

	int nTotalClasses = 0;
	int nTotalFields = 0;
	for (const char* szModule : kModules)
	{
		__try
		{
			CSchemaSystemTypeScope* pScope = I::SchemaSystem->FindTypeScopeForModule(szModule);
			if (pScope == nullptr)
				continue;
			auto* pEntries = pScope->pDeclaredClasses;
			const auto uCount = pScope->uNumDeclaredClasses;
			if (pEntries == nullptr || uCount <= 0 || uCount > 200000)
				continue;
			int nClasses = 0, nFields = 0;
			for (int i = 0; i < uCount; ++i)
			{
				__try
				{
					CSchemaDeclaredClass* pDeclared = pEntries[i].pDeclaredClass;
					if (pDeclared == nullptr) continue;
					CSchemaClassBinding* pClass = pDeclared->pClass;
					if (pClass == nullptr || pClass->szName == nullptr || pClass->pFields == nullptr || pClass->uNumFields <= 0 || pClass->uNumFields > 10000)
						continue;
					++nClasses;
					for (int f = 0; f < pClass->uNumFields; ++f)
					{
						CSchemaField& field = pClass->pFields[f];
						if (field.szName == nullptr) continue;
						const std::uint32_t off = static_cast<std::uint32_t>(field.uOffset);
						char key[512];
						std::snprintf(key, sizeof(key), "%s->%s", pClass->szName, field.szName);
						g_SchemaData.push_back(SchemaData_t{ FNV1A::Hash(key), off });
						++nFields;
						if (fp) std::fprintf(fp, "%s = 0x%X\n", key, off);
					}
				}
				__except (EXCEPTION_EXECUTE_HANDLER) { continue; }
			}
			nTotalClasses += nClasses; nTotalFields += nFields;
			L_PRINT(LOG_INFO) << CS_XOR("found \"") << nClasses << CS_XOR("\" schema classes and \"") << nFields << CS_XOR("\" fields in module: ") << szModule;
		}
		__except (EXCEPTION_EXECUTE_HANDLER)
		{
			L_PRINT(LOG_WARNING) << CS_XOR("schema module crashed: ") << szModule;
		}
	}
	if (fp) std::fclose(fp);
	L_PRINT(LOG_INFO) << CS_XOR("schema total: ") << nTotalClasses << CS_XOR(" classes, ") << nTotalFields << CS_XOR(" fields");
	return I::SchemaSystem != nullptr;
}

std::uint32_t SCHEMA::GetOffset(const FNV1A_t uHashedFieldName)
{
	for (const auto& it : g_SchemaData)
		if (it.uHashedFieldName == uHashedFieldName)
			return it.uOffset;
	return 0U;
}

std::uint32_t SCHEMA::GetOffset(const FNV1A_t uHashedFieldName, const char* szName)
{
	if (const std::uint32_t u = GetOffset(uHashedFieldName); u != 0U)
		return u;
	if (szName == nullptr) return 0U;
	const char* p = std::strstr(szName, "->");
	if (p == nullptr) return 0U;
	char szClass[256]; char szField[256];
	const std::size_t cLen = static_cast<std::size_t>(p - szName);
	if (cLen == 0 || cLen >= sizeof(szClass)) return 0U;
	std::memcpy(szClass, szName, cLen); szClass[cLen] = '\0';
	CRT::StringCopy(szField, p + 2);
	for (const char* szModule : kModules)
	{
		const std::uint32_t off = LookupDirect(szModule, szClass, szField);
		if (off != 0U)
		{
			g_SchemaData.push_back(SchemaData_t{ uHashedFieldName, off });
			return off;
		}
	}
	return 0U;
}

std::uint32_t SCHEMA::GetForeignOffset(const char* szModulenName, const FNV1A_t /*uHashedClassName*/, const FNV1A_t uHashedFieldName)
{
	(void)szModulenName; (void)uHashedFieldName;
	return 0U;
}