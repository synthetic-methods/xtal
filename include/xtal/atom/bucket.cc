#pragma once
#include "./any.cc"

#include "./couple.hh"



#include "./bucket.hh"
XTAL_ENV_(push)
namespace xtal::atom::_test
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////

//atic_assert(xtd::trivially_initializable<bucket_t<float[2]>>);
static_assert(xtd::trivially_destructible<bucket_t<float[2]>>);
static_assert(xtd::trivially_copyable<bucket_t<float[2]>>);
static_assert(xtd::trivially_movable<bucket_t<float[2]>>);
//atic_assert(atomic_q<bucket_t<float[2]>>);

static_assert(bond::pack_size_q<bucket_t<double[2]>>);

static_assert(fixed_shaped_q<bucket_t<int(&)[1]>>);
static_assert(fixed_valued_q<bucket_t<int(&)[1]>>);

static_assert( objective_q<bucket_t<int   [1]>>);
static_assert(subjective_q<bucket_t<int(&)[1]>>);


////////////////////////////////////////////////////////////////////////////////
/**/
TAG_("bucket")
{
	using U_fit = bond::fit<>;
	using U_delta = typename U_fit::delta_type;
	using U_sigma = typename U_fit::sigma_type;
	using U_alpha = typename U_fit::alpha_type;
	using U_aphex = typename U_fit::aphex_type;
	using Z_alpha = couple_t<U_alpha, U_alpha>;
	using Z_aphex = couple_t<U_aphex, Z_alpha>;

	using W_alpha = bucket_t<U_alpha[2]>; using U_alpha_ = bucket_t<U_alpha(&)[1]>;
	using W_aphex = bucket_t<U_aphex[2]>; using U_aphex_ = bucket_t<U_aphex(&)[1]>;

	TRY_("bucket construction   (homogeneous)")
	{
		auto  const bar = U_aphex{1, 1};
		auto  const baz = U_aphex{2, 1};
		using       Foo = bucket_t<U_aphex[2]>;
		//\
		auto        foo =      Foo(bar, baz);
		auto        foo = bucket_f(bar, baz);
		TRUE_(bond::pack_item_f<0   >(foo) == U_aphex{1, 1});

	}
	TRY_("bucket construction (heterogeneous)")
	{
		auto  const bar = Z_aphex{U_aphex{1, 1}, Z_alpha{1, 1}};
		auto  const baz = Z_aphex{U_aphex{2, 1}, Z_alpha{2, 1}};
		using       Foo = bucket_t<Z_aphex[2]>;
		//\
		auto        foo =      Foo(bar, baz);
		auto        foo = bucket_f(bar, baz);
		TRUE_(bond::pack_item_f<0, 0>(foo) == U_aphex{1, 1});

	}
	TRY_("bucket nesting")
	{
		using Z_alpha = bucket_t<U_alpha[2][4][6]>;

		TRUE_(2 == fluid_shaped<         Z_alpha                                    >::extent());
		TRUE_(4 == fluid_shaped<typename Z_alpha::value_type                        >::extent());
		TRUE_(6 == fluid_shaped<typename Z_alpha::value_type::value_type            >::extent());
		TRUE_(0 == fluid_shaped<typename Z_alpha::value_type::value_type::value_type>::extent());

	}
	TRY_("bucket expansion")
	{
		using W3 = bucket_t<             U_alpha[3]>;
		using W2 = bucket_t<             U_alpha[2]>;
		using D2 = bucket_t<union _PLUS, U_alpha[2]>;
		using C2 = bucket_t<std::plus<>, U_alpha[2]>;
		using B2 = typename C2::template form_t<U_delta, U_delta>;

		static_assert(2 == D2::size());
		static_assert(2 == C2::size());
		static_assert(2 == B2::size());

		static_assert(bond::classify_tab_p<union _PLUS, D2>);
		static_assert(bond::classify_tab_p<std::plus<>, C2>);
		static_assert(bond::classify_tab_p<std::plus<>, B2>);

		static_assert(bond::identify_tab_p<union _PLUS, D2>);
		static_assert(bond::identify_tab_p<std::plus<>, C2>);
		static_assert(bond::identify_tab_p<std::plus<>, B2>);

		static_assert(bond::identify_tab_q<D2, union _PLUS, tag<bucket_t>>);
		static_assert(bond::identify_tab_q<C2, std::plus<>, tag<bucket_t>>);
		static_assert(bond::identify_tab_q<B2, std::plus<>, tag<bucket_t>>);

		static_assert(different_q<W2, D2>);
		static_assert(different_q<W2, C2>);
		static_assert(different_q<W2, B2>);

		auto w2 = W2{1, 2}; auto _w3 = w2.twin(cardinal_constant_t<3>{});
		auto w3 = W3{1, 2};

		TRUE_(w3[0] == _w3[0]);
		TRUE_(w3[1] == _w3[1]);
	//	TRUE_(w3[2] == _w3[2]);
	//	TRUE_(w3    == _w3   );
	//	TODO: Make this work with CLang/RELEASE...

	}
	TRY_("bucket slicing (array)")
	{
		using W = bucket_t<U_alpha[2]>;

		W w{1, 2};

		auto  u = w.self(-one);
		TRUE_(w == W{1, 2});
		u[0] = 3;
		TRUE_(w == W{3, 2});

		TRUE_(w.size() == 2);
		TRUE_(u.size() == 1);

	}
//	TRY_("bucket slicing (tuple)")
//	{
//		using W = bucket_t<U_alpha, U_sigma>;
//		W w{1, 2};
//
//		auto  u = w.self(-one);
//		TRUE_(w == W{1, 2});
//		u[0] = 3;
//		TRUE_(w == W{3, 2});
//
//		TRUE_(w.size() == 2);
//		TRUE_(u.size() == 1);
//
//	}
	TRY_("bucket equality")
	{
		W_alpha w_alpha{ 1 ,  2 };
		W_aphex w_aphex{{1}, {2}};

		TRUE_(W_alpha{ 1 ,  2 } == w_alpha);
		TRUE_(W_aphex{{1}, {2}} == w_aphex);

	}
}
/***/

///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
