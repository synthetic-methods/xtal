#pragma once
#include "./any.cc"
#include "./diagonal.hh"// testing...





XTAL_ENV_(push)
namespace xtal::atom::_test
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////

static_assert(bond::tagged_as_p<diagonal_t, diagonal_t<int[2]>>);
static_assert(diagonal_q<diagonal_t<int[2]>, null_type[2]>);

static_assert(complete_q<diagonal_t<float, double>>);

static_assert(xtd::same_cast_as<std::array<float, 2>,
	XTAL_ALL_(XTAL_ANY_(diagonal_t<float(&)[2]>)*XTAL_ANY_(diagonal_t<float(&)[2]>))>
);


////////////////////////////////////////////////////////////////////////////////

TAG_("diagonal")
{
	using T_fit = bond::fit<>;
	using T_delta = typename T_fit::delta_type;
	using T_sigma = typename T_fit::sigma_type;
	using T_alpha = typename T_fit::alpha_type;
	using T_aphex = typename T_fit::aphex_type;

	using U = unsigned;
	using V =   signed;

	using U0 = diagonal_t<U[0] >; using _U0 = bundle_t<U[0] >;
	using V0 = diagonal_t<V[0] >; using _V0 = bundle_t<V[0] >;
	using U1 = diagonal_t<U[1] >; using _U1 = bundle_t<U[1] >;
	using V1 = diagonal_t<V[1] >; using _V1 = bundle_t<V[1] >;
	using U2 = diagonal_t<U[2] >; using _U2 = bundle_t<U[2] >;
	using V2 = diagonal_t<V[2] >; using _V2 = bundle_t<V[2] >;
	using UV = diagonal_t<U, V>; using _UV = bundle_t<U, V>;
	using VU = diagonal_t<V, U>; using _VU = bundle_t<V, U>;

	TRY_("diagonal typing")
	{
		static_assert(    bond::tab_comparable_q< V1,  V1>);// `    ==` (shallow)
		static_assert(not bond::tab_comparable_q< V1, _V1>);// `not ==` (shallow)
		static_assert(    bond::tab_compatible_q< V1,  V1>);// `    ==`
		static_assert(not bond::tab_compatible_q< V1, _V1>);// `not ==`

		static_assert(    bond::tab_precedence_p< V1, _V1>);// `    <=`
		static_assert(not bond::tab_preference_p< V1,  V1>);// `    < `
		static_assert(not bond::tab_precedence_p<_V1,  V1>);// `not <=`
		static_assert(not bond::tab_preference_p<_V1,  V1>);// `not < `

		U0 u0{}; V0 v0{};
		U1 u1{}; V1 v1{};
		U2 u2{}; V2 v2{};
		UV uv{}; VU vu{};

		TRUE_(v1.size() == v1.twin().size());
		TRUE_(v1.size() == (1234*v1).size());
		TRUE_(v1.size() == (v1*1234).size());

	};
	TRY_("diagonal construction")
	{
		V2 v2 = 1;
		TRUE_(v2 == V2{1, 1});
		TRUE_(v2 == V2{1, 0} + V2{0, 1});
		TRUE_(v2 == V2(2) - V2(1));
		TRUE_(v2 == V2(2) / V2(2));

		auto v2x2 = v2*2;
		static_assert(same_q<decltype(v2x2), V2>);
		quantity_t<V2[2], xtd::plus_multiplies<>>{2*v2, 2*v2};

	};
}


///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
