#pragma once
#include "./any.cc"

#include "./couple.hh"



#include "./differential.hh"
XTAL_ENV_(push)
namespace xtal::atom::_test
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////

//atic_assert(atomic_q<differential_t<float[2]>>);


////////////////////////////////////////////////////////////////////////////////

TAG_("atom", "differential")
{
	using U_fit = bond::fit<>;
	using U_delta = typename U_fit::delta_type;
	using U_sigma = typename U_fit::sigma_type;
	using U_alpha = typename U_fit::alpha_type;
	using U_aphex = typename U_fit::aphex_type;
	using Z_alpha = couple_t<U_alpha, U_alpha>;
	using Z_aphex = couple_t<U_aphex, Z_alpha>;

	using D1 = differential_t<xtd::plus<>, int[1]>;
	using D2 = differential_t<xtd::plus<>, int[2]>;
	using D3 = differential_t<xtd::plus<>, int[3]>;
	using D4 = differential_t<xtd::plus<>, int[4]>;

	TRY_("differential initialization")
	{
		D4 d4{1000};
		TRUE_(d4 == D4{1000, 0, 0, 0});

	}
	TRY_("differential construction   (homogeneous)")
	{
		auto  const bar = U_aphex{1, 1};
		auto  const baz = U_aphex{2, 1};
		using       Foo = differential_t<xtd::multiplies<>, U_aphex[2]>;
		//\
		auto        foo =                       Foo(bar, baz);
		auto        foo = differential_f<xtd::multiplies<>>(bar, baz);
		++foo;
		TRUE_(bond::pack_item_f<0   >(foo) == U_aphex{1, 3});

	}
	TRY_("differential construction (heterogeneous)")
	{
		auto  const bar = Z_aphex{U_aphex{1, 1}, Z_alpha{1, 1}};
		auto  const baz = Z_aphex{U_aphex{2, 1}, Z_alpha{2, 1}};
		using       Foo = differential_t<xtd::multiplies<>, Z_aphex[2]>;
		//\
		auto        foo =                       Foo(bar, baz);
		auto        foo = differential_f<xtd::multiplies<>>(bar, baz);
		++foo;
		TRUE_(bond::pack_item_f<0, 0>(foo) == U_aphex{1, 3});

	}
	TRY_("differential integration")
	{
		D4 d4{1000, 100, 10, 1};

		TRUE_(++d4 == D4{1100, 110, 11, 1});
		TRUE_(++d4 == D4{1210, 121, 12, 1});
		TRUE_(++d4 == D4{1331, 133, 13, 1});
		TRUE_(--d4 == D4{1210, 121, 12, 1});
		TRUE_(--d4 == D4{1100, 110, 11, 1});

	}
	TRY_("differential addition")
	{
		D2 d2_0{2, 2};
		D2 d2_1{5, 7};

		TRUE_(d2_0 + d2_1 == D2{ 7,  9});
		d2_0 += d2_1;
		TRUE_(d2_0        == D2{ 7,  9});

	}
}


///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
