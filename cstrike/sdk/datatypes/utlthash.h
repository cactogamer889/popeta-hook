#pragma once

class CUtlMemoryPool
{
public:
	int Count() const { return m_nBlocksAllocated; }
	int PeakCount() const { return m_nPeakAlloc; }
	int BlockSize() const { return m_nBlockSize; }

protected:
	int m_nBlockSize;        // 0x0000
	int m_nBlocksPerBlob;    // 0x0004
	int m_nGrowMode;         // 0x0008
	int m_nBlocksAllocated;  // 0x000C
	int m_nPeakAlloc;        // 0x0010
	unsigned short m_nAlignment; // 0x0014
	unsigned short m_nNumBlobs;  // 0x0016
	MEM_PAD(0x8);            // 0x0018 m_ppTailOfFreeList etc (tslist base)
	MEM_PAD(0x20);           // 0x0020
	void* m_pBlobHead;       // 0x0048
	int m_nTotalSize;        // 0x0050
	MEM_PAD(0xC);            // 0x0054
};
using UtlTSHashHandle_t = std::uintptr_t;

inline unsigned HashIntConventional(const int n)
{
	unsigned hash = 0xAAAAAAAA + (n & 0xFF);
	hash = (hash << 5) + hash + ((n >> 8) & 0xFF);
	hash = (hash << 5) + hash + ((n >> 16) & 0xFF);
	hash = (hash << 5) + hash + ((n >> 24) & 0xFF);
	return hash;
}

template <int nBucketCount, class tKey = std::uintptr_t>
class CUtlTSHashGenericHash
{
public:
	static int Hash(const tKey& Key, int nBucketMask)
	{
		int nHash = HashIntConventional(static_cast<int>(reinterpret_cast<std::uintptr_t>(Key)));
		if (nBucketCount <= UINT16_MAX)
			nHash ^= (nHash >> 16);
		if (nBucketCount <= UINT8_MAX)
			nHash ^= (nHash >> 8);
		return (nHash & nBucketMask);
	}

	static bool Compare(const tKey& lhs, const tKey& rhs)
	{
		return lhs == rhs;
	}
};

template <class tElement, int nBucketCount = 256, class tKey = std::uintptr_t, class tHashFuncs = CUtlTSHashGenericHash<nBucketCount, tKey>, int nAlignment = 0>
class CUtlTSHash
{
	static constexpr int nBucketMask = nBucketCount - 1;
public:
	static constexpr UtlTSHashHandle_t InvalidHandle()
	{
		return static_cast<UtlTSHashHandle_t>(0);
	}

	UtlTSHashHandle_t Find(tKey uiKey)
	{
		const int iBucket = tHashFuncs::Hash(uiKey, nBucketMask);
		const HashBucket_t& hashBucket = aBuckets[iBucket];
		return Find(uiKey, hashBucket.pFirst, hashBucket.pFirstUncommited);
	}

	int Count() const
	{
		return EntryMemory.Count();
	}

	int GetElements(int nFirstElement, int nCount, UtlTSHashHandle_t* pHandles) const
	{
		int nIndex = 0;
		for (int nBucketIndex = 0; nBucketIndex < nBucketCount; nBucketIndex++)
		{
			const HashBucket_t& hashBucket = aBuckets[nBucketIndex];

			HashFixedData_t* pElement = hashBucket.pFirstUncommited;
			for (; pElement; pElement = pElement->pNext)
			{
				if (--nFirstElement >= 0)
					continue;

				pHandles[nIndex++] = reinterpret_cast<UtlTSHashHandle_t>(pElement);

				if (nIndex >= nCount)
					return nIndex;
			}
		}
		return nIndex;
	}

	tElement& Element(UtlTSHashHandle_t hHash)
	{
		return ((HashFixedData_t*)(hHash))->Data;
	}

	const tElement& Element(UtlTSHashHandle_t hHash) const
	{
		return reinterpret_cast<HashFixedData_t*>(hHash)->Data;
	}

	tElement& operator[](UtlTSHashHandle_t hHash)
	{
		return reinterpret_cast<HashFixedData_t*>(hHash)->Data;
	}

	const tElement& operator[](UtlTSHashHandle_t hHash) const
	{
		return reinterpret_cast<HashFixedData_t*>(hHash)->Data;
	}

	tKey GetID(UtlTSHashHandle_t hHash) const
	{
		return reinterpret_cast<HashFixedData_t*>(hHash)->uiKey;
	}

private:
	template <typename tData>
	struct HashFixedDataInternal_t
	{
		tKey uiKey;
		HashFixedDataInternal_t<tData>* pNext;
		tData Data;
	};

	using HashFixedData_t = HashFixedDataInternal_t<tElement>;

	struct HashBucket_t
	{
		std::uintptr_t nAddLock; // 0x00
		HashFixedData_t* pFirst; // 0x08
		HashFixedData_t* pFirstUncommited; // 0x10
	};
	UtlTSHashHandle_t Find(tKey uiKey, HashFixedData_t* pFirstElement, HashFixedData_t* pLastElement)
	{
		for (HashFixedData_t* pElement = pFirstElement; pElement != pLastElement; pElement = pElement->pNext)
		{
			if (tHashFuncs::Compare(pElement->uiKey, uiKey))
				return reinterpret_cast<UtlTSHashHandle_t>(pElement);
		}

		return InvalidHandle();
	}

	CUtlMemoryPool EntryMemory; // 0x0000
	HashBucket_t aBuckets[nBucketCount]; // 0x0060
	bool bNeedsCommit; // 0x1860
};

