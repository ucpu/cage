#include <vector>

#include <cage-core/algorithms.h>

#include "main.h"

namespace
{
	template<class T>
	void testWithType()
	{
		std::vector<T> vec;
		vec.push_back({});
		vec.push_back(m);
		vec.push_back({});
		vec.push_back(m);
		vec.push_back({});
		vec.push_back(m);

		CAGE_TEST(!rangeIsSorted(vec));
		CAGE_TEST(rangesAreEqual(vec, vec));

		const auto srt = rangeSort(vec);
		CAGE_TEST(srt.size() == vec.size());
		CAGE_TEST(rangeIsSorted(srt));
		CAGE_TEST(!rangeIsSorted(vec));
		CAGE_TEST(!rangesAreEqual(vec, srt));

		CAGE_TEST(setContains(srt, T()));
		CAGE_TEST(setContains(srt, m));
		CAGE_TEST(!setContains(srt, T(13)));

		setUnion(srt, srt);
		setIntersection(srt, srt);
		setDifference(srt, srt);
	}
}

void testAlgorithms()
{
	CAGE_TESTCASE("algorithms");
	testWithType<uint32>();
	testWithType<sint64>();
	testWithType<EntityId>();
	testWithType<Time>();
}
