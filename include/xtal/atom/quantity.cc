#pragma once
#include "./any.cc"

#include "../occur/any.cc"



#include "./quantity.hh"
XTAL_ENV_(push)
namespace xtal::atom::_test
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////

TAG_("atom", "quantity")
{
	using _fit = bond::fit<>;
	using T_delta = typename _fit::delta_type;
	using T_sigma = typename _fit::sigma_type;
	using T_alpha = typename _fit::alpha_type;
	using T_aphex = typename _fit::aphex_type;

	using A0 = int;
	using A1 = quantity_t<A0[1], xtd::plus            <>>;
	using A2 = quantity_t<A0[2], xtd::plus            <>>;
	using A3 = quantity_t<A0[3], xtd::plus            <>>;
	using A4 = quantity_t<A0[4], xtd::plus            <>>;

	static_assert(tabbed_as_q<A4, xtd::plus<>>);
	static_assert(tabbed_as_q<A4, null_type[4]>);
	static_assert(tabbed_as_q<A4, xtd::plus<>[4]>);
	static_assert(tabbed_is_q<A4, bond::tag<quantity_t>>);
	static_assert(not tabbed_as_q<A4, xtd::multiplies<>[4]>);

	using M0 = int;
	using M1 = quantity_t<M0[1], xtd::     multiplies <>>;
	using M2 = quantity_t<M0[2], xtd::     multiplies <>>;
	using M3 = quantity_t<M0[3], xtd::     multiplies <>>;
	using M4 = quantity_t<M0[4], xtd::     multiplies <>>;

	using Z0 = int;
	using Z1 = quantity_t<Z0[1], xtd::plus_multiplies <>>;
	using Z2 = quantity_t<Z0[2], xtd::plus_multiplies <>>;
	using Z3 = quantity_t<Z0[3], xtd::plus_multiplies <>>;
	using Z4 = quantity_t<Z0[4], xtd::plus_multiplies <>>;

	using foo = occur::reinferred_t<class A_level, typename bond::fit<>::alpha_type>;
//	using bar = quantity_t<xtd::plus_multiplies<foo>[1]>;
//	using baz = typename bar::template form_t<foo, foo>;

	TRY_("partial construction")
	{
		A4 d4{1000};

		TRUE_(d4 == A4{1000, 0, 0, 0});

	}
	TRY_("quantity addition")
	{
		A2 d2_0{2, 2};
		A2 d2_1{5, 7};
		A2 d2_2 = d2_0 + d2_1;

		d2_0 += d2_1;
		TRUE_(d2_0 == A2{ 7,  9});
		TRUE_(d2_2 == A2{ 7,  9});

	}
	TRY_("quantity multiplication")
	{
		M2 d2_0{2, 2};
		M2 d2_1{5, 7};

		TRUE_(d2_0*d2_1 == M2{10, 14});
		d2_0 *= d2_1;
		TRUE_(d2_0      == M2{10, 14});

		using W =  quantity_t<xtd::multiplies<>, T_aphex, T_alpha>;
		auto  x =  W{2, 3};
		auto  y =  W{4, 9};
		auto  z =  y*T_alpha{3};
		TRUE_(z == W{12, 27});

	}
	TRY_("quantity multiplication and addition")
	{
		Z2 d2_0{2, 2};
		Z2 d2_1{5, 7};
		Z2 d2_2 = d2_0*d2_1;
		Z2 d2_3 = d2_0*d2_1*Z0{3};
		Z2 d2_4 = Z0{3}*d2_0*d2_1;

		d2_0 *= d2_1;
		TRUE_(d2_0 == Z2{10, 14});
		TRUE_(d2_2 == Z2{10, 14});

		d2_0 *= Z0{3};
		TRUE_(d2_0 == Z2{30, 42});
		TRUE_(d2_3 == Z2{30, 42});
		TRUE_(d2_4 == Z2{30, 42});

		using W =  quantity_t<T_aphex, T_alpha, xtd::plus_multiplies<>>;
		auto  x =  W{2, 3};
		auto  y =  W{4, 9};
		auto  z =  y*T_alpha{3};
		TRUE_(z == W{12, 27});

		auto  zoo = d2_0.twin(+one);
		using Zoo = decltype(zoo);
		TRUE_(Zoo::size() == 3);
		TRUE_(quantity_q<Zoo, xtd::plus_multiplies<>>);
		TRUE_(quantity_q<Zoo, xtd::     multiplies<>>);
		TRUE_(quantity_q<Zoo, xtd::plus           <>>);
		TRUE_(same_q<Zoo, Z3>);

	}
}


///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
