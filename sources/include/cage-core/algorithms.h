#ifndef guard_algorithms_h_drz56fgu4iku6tdrser
#define guard_algorithms_h_drz56fgu4iku6tdrser

#include <algorithm>

#include <cage-core/math.h>
#include <cage-core/pointerRangeHolder.h>

namespace cage
{
	template<class T>
	bool rangesAreEqual(PointerRange<const T> a, PointerRange<const T> b)
	{
		if (a.size() != b.size())
			return false;
		if (!std::is_constant_evaluated())
		{
			if constexpr (std::is_trivially_copyable_v<T>)
				return detail::memcmp(a.data(), b.data(), a.size() * sizeof(T)) == 0;
		}
		return std::equal(a.begin(), a.end(), b.begin(), b.end());
	}
	template<class C1, class C2>
	auto rangesAreEqual(const C1 &container1, const C2 &container2)
	{
		using T = typename C1::value_type;
		return rangesAreEqual<T>(PointerRange<const T>(container1), PointerRange<const T>(container2));
	}

	template<class T>
	bool rangeIsSorted(PointerRange<const T> range)
	{
		return std::is_sorted(range.begin(), range.end());
	}
	template<class C>
	auto rangeIsSorted(const C &container)
	{
		using T = typename C::value_type;
		return rangeIsSorted<T>(PointerRange<const T>(container));
	}

	template<class T>
	Holder<PointerRange<T>> rangeSort(PointerRange<const T> range) // makes a new range with sorted copy of the input
	{
		PointerRangeHolder<T> r(range);
		std::sort(r.begin(), r.end());
		return r;
	}
	template<class C>
	auto rangeSort(const C &container)
	{
		using T = typename C::value_type;
		return rangeSort<T>(PointerRange<const T>(container));
	}

	template<class T>
	bool setContains(PointerRange<const T> a, const T &b) // test if a contains b
	{
		CAGE_ASSERT(rangeIsSorted(a));
		return std::binary_search(a.begin(), a.end(), b);
	}
	template<class C, class P>
	auto setContains(const C &container, const P &b)
	{
		using T = typename C::value_type;
		return setContains<T>(PointerRange<const T>(container), b);
	}

	template<class T>
	Holder<PointerRange<T>> setUnion(PointerRange<const T> a, PointerRange<const T> b) // a || b
	{
		CAGE_ASSERT(rangeIsSorted(a));
		CAGE_ASSERT(rangeIsSorted(b));
		PointerRangeHolder<T> r;
		r.resize(a.size() + b.size());
		r.resize(std::set_union(a.begin(), a.end(), b.begin(), b.end(), r.begin()) - r.begin());
		return r;
	}
	template<class C1, class C2>
	auto setUnion(const C1 &container1, const C2 &container2)
	{
		using T = typename C1::value_type;
		return setUnion<T>(PointerRange<const T>(container1), PointerRange<const T>(container2));
	}

	template<class T>
	Holder<PointerRange<T>> setIntersection(PointerRange<const T> a, PointerRange<const T> b) // a && b
	{
		CAGE_ASSERT(rangeIsSorted(a));
		CAGE_ASSERT(rangeIsSorted(b));
		PointerRangeHolder<T> r;
		r.resize(max(a.size(), b.size()));
		r.resize(std::set_intersection(a.begin(), a.end(), b.begin(), b.end(), r.begin()) - r.begin());
		return r;
	}
	template<class C1, class C2>
	auto setIntersection(const C1 &container1, const C2 &container2)
	{
		using T = typename C1::value_type;
		return setIntersection<T>(PointerRange<const T>(container1), PointerRange<const T>(container2));
	}

	template<class T>
	Holder<PointerRange<T>> setDifference(PointerRange<const T> a, PointerRange<const T> b) // a && ~b
	{
		CAGE_ASSERT(rangeIsSorted(a));
		CAGE_ASSERT(rangeIsSorted(b));
		PointerRangeHolder<T> r;
		r.resize(a.size());
		r.resize(std::set_difference(a.begin(), a.end(), b.begin(), b.end(), r.begin()) - r.begin());
		return r;
	}
	template<class C1, class C2>
	auto setDifference(const C1 &container1, const C2 &container2)
	{
		using T = typename C1::value_type;
		return setDifference<T>(PointerRange<const T>(container1), PointerRange<const T>(container2));
	}
}

#endif // guard_algorithms_h_drz56fgu4iku6tdrser
