#pragma once
#include "../any.cc"
#include "./any.hh"// testing...




/**/
XTAL_ENV_(push)
namespace xtal::cell::_test
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////

using namespace xtal::_test;


////////////////////////////////////////////////////////////////////////////////

class foo_a;
class goo_a;
class bar_a;
class baz_a;

template <typename ...As>
using bar_baz = confined<void
,	infers<bar_a, int>
,	infers<baz_a, int>
,	any<As>...
>;
template <typename ...As>
using bar_baz_t = typename bar_baz<As...>::type;


TAG_("cell", "matching")
{
	TRY_("any root")
	{
		TRUE_(any_q<bar_baz_t<     >>);
		TRUE_(any_q<bar_baz_t<foo_a>>);

		TRUE_(any_p<bar_baz_t<foo_a       >              >);
		TRUE_(any_p<bar_baz_t<foo_a       >, foo_a       >);
		TRUE_(any_p<bar_baz_t<foo_a, goo_a>,        goo_a>);
		TRUE_(any_p<bar_baz_t<foo_a, goo_a>, foo_a, goo_a>);

	//	UNTRUE_(any_p<bar_baz_t<foo_a       >,        goo_a>);
	//	UNTRUE_(any_p<bar_baz_t<foo_a, goo_a>, goo_a, foo_a>);

	}
	TRY_("any inline")
	{
		TRUE_(any_q<bar_baz_t<>              >);
		TRUE_(any_p<bar_baz_t<>              >);
		TRUE_(any_p<bar_baz_t<>,        baz_a>);
		TRUE_(any_p<bar_baz_t<>, bar_a, baz_a>);

	}
	TRY_("any combined")
	{
		TRUE_(any_p<bar_baz_t<foo_a>                     >);
		TRUE_(any_p<bar_baz_t<foo_a>,               foo_a>);
		TRUE_(any_p<bar_baz_t<foo_a>,        baz_a, foo_a>);
		TRUE_(any_p<bar_baz_t<foo_a>, bar_a, baz_a, foo_a>);

	}
}


////////////////////////////////////////////////////////////////////////////////
/**/
TAG_("cell", "traversal")
{
	using qux = confined<void
	,	infers<foo_a, int>
	,	infers<bar_a, int>
	,	infers<baz_a, int>
	>;
	using U_qux = typename qux::type;
	
	TRY_("partial access")
	{
		U_qux u_qux(0, 1, 2);

		TRUE_(0 == u_qux.template head<constant_t<0>>());
		TRUE_(1 == u_qux.template head<constant_t<1>>());
		TRUE_(2 == u_qux.template head<constant_t<2>>());
	//	TRUE_(3 == u_qux.template head<constant_t<3>>());// Fails!

		TRUE_(0 == u_qux.template head<foo_a>());
		TRUE_(1 == u_qux.template head<bar_a>());
		TRUE_(2 == u_qux.template head<baz_a>());

		TRUE_(2 == u_qux.template head<bar_a, baz_a>());
	//	TRUE_(1 != u_qux.template head<baz_a, bar_a>());// Fails!
		
	//	TRUE_(    any_p<U_qux, constant_t<1>>);
	//	TRUE_(    any_p<U_qux, bar_a, baz_a>);
	//	TRUE_(not any_p<U_qux, baz_a, bar_a>);
	//	UNTRUE_(requires {u_qux.template head<baz_a, bar_a>();});// Shouldn't fail?

	}
	TRY_("partial reconstruction")
	{
		auto u_qux = U_qux(1, 2, 3);

		(void) u_qux.self(11);
		TRUE_(get<0>(u_qux) == 11);
		TRUE_(get<1>(u_qux) ==  2);
		TRUE_(get<2>(u_qux) ==  3);

		(void) u_qux.self(111, 222);
		TRUE_(get<0>(u_qux) == 111);
		TRUE_(get<1>(u_qux) == 222);
		TRUE_(get<2>(u_qux) ==   3);

		(void) u_qux.template self<constant_t<1>>(2222, 3333);
		TRUE_(get<0>(u_qux) ==  111);//!
		TRUE_(get<1>(u_qux) == 2222);
		TRUE_(get<2>(u_qux) == 3333);

		(void) u_qux.template self<baz_a>(33333);
		TRUE_(get<0>(u_qux) ==   111);
		TRUE_(get<1>(u_qux) ==  2222);
		TRUE_(get<2>(u_qux) == 33333);

	}
}
/***/

////////////////////////////////////////////////////////////////////////////////
/**/
TAG_("cell", "conversion")
{
	TRY_("tuple")
	{
		using namespace bond;

		using U_foo = confined_t<defer<bool>, defer<int>, defer<float>>;
		//\
		auto const foo = U_foo(1, 2, 3);
		auto const foo = U_foo(true, 2, 3.F);
		auto const bar = foo.pack();
		using U_bar = XTAL_ALL_(bar);

	//	static_assert(std::same_as<U_bar, std::tuple<bool, int, float>>);

		//\
		auto baz = (U_bar) foo;
		auto baz = foo.pack();
		TRUE_(get<0>(baz) == get<0>(bar));
		TRUE_(get<1>(baz) == get<1>(bar));
		TRUE_(get<2>(baz) == get<2>(bar));

		//\
		TRUE_(6 == std::apply([] (auto &&...oo) XTAL_0FN_(to) (XTAL_REF_(oo) +...+ 0), foo));// nope...
		TRUE_(6 == std::apply([] (auto &&...oo) XTAL_0FN_(to) (XTAL_REF_(oo) +...+ 0), bond::repack_f(foo)));
	//	TRUE_(6 ==   foo.apply([] (auto &&...oo) XTAL_0FN_(to) (XTAL_REF_(oo) +...+ 0)));
		TRUE_(3 == std::tuple_size_v<U_foo>);
		TRUE_(3 == std::tuple_size_v<U_bar>);

		auto [_1, _2, _3] = foo;
		TRUE_(_1 == 1);
		TRUE_(_2 == 2);
		TRUE_(_3 == 3);
		TRUE_(get<0>(foo) == 1);
		TRUE_(get<1>(foo) == 2);
		TRUE_(get<2>(foo) == 3);
		TRUE_(get<0>(foo) == get<0>(bar));
		TRUE_(get<1>(foo) == get<1>(bar));
		TRUE_(get<2>(foo) == get<2>(bar));

		TRUE_(same_q<std::tuple_element_t<0, U_foo>,  bool>);
		TRUE_(same_q<std::tuple_element_t<1, U_foo>,   int>);
		TRUE_(same_q<std::tuple_element_t<2, U_foo>, float>);
		TRUE_(same_q<std::tuple_element_t<0, U_foo>, std::tuple_element_t<0, U_bar>>);
		TRUE_(same_q<std::tuple_element_t<1, U_foo>, std::tuple_element_t<1, U_bar>>);
		TRUE_(same_q<std::tuple_element_t<2, U_foo>, std::tuple_element_t<2, U_bar>>);

	}
}
/***/

////////////////////////////////////////////////////////////////////////////////

TAG_("cell", "composition")
{
	class L_aim;
	class L_hyp;
	class L_foo;

	using T_aim = reinferred_t<L_aim[4]>;
	using T_hyp = reinferred_t<L_hyp[2]>;
	using T_opt = reinferred_t<L_aim[4], L_hyp[2]>;
	
	TRY_("task")
	{
		auto t_opt = T_opt(0b1'10u);
		TRUE_(0b10 == t_opt.template head<constant_t<0>>());
		TRUE_(0b1  == t_opt.template head<constant_t<1>>());
		TRUE_(0b10 == t_opt.template head<L_aim>());
		TRUE_(0b1  == t_opt.template head<L_hyp>());
		TRUE_(sizeof(T_opt) == sizeof(T_aim));
		TRUE_(sizeof(T_opt) == sizeof(T_hyp));
	//	TRUE_(any_p<T_opt, L_aim>);
//		TRUE_(any_p<T_opt, L_hyp>);
		TRUE_(complete_q<T_opt::self_s<L_aim>>);
		TRUE_(complete_q<T_opt::self_s<L_hyp>>);
	//	UNTRUE_(complete_q<T_opt::self_s<L_foo>>);
		TRUE_(8 == T_opt::cardinality());
		TRUE_(4 == T_aim::cardinality());
		TRUE_(2 == T_hyp::cardinality());

	}
}


////////////////////////////////////////////////////////////////////////////////

TAG_("cell", "inference")
{
	class L_order;
	using T_order = reinferred_t<L_order, bond::seek_in_t<1, 2>>;
	
	TRY_("task")
	{
		T_order constexpr ord{1};
		TRUE_(2 == ord.cardinality());
		TRUE_(1 == ord.head());
		TRUE_(0 == (size_type) ord);

	}
}


////////////////////////////////////////////////////////////////////////////////

TAG_("cell", "operatoins")
{
	using T_foo = reinferred_t<union FOO, double>;
	
	TRY_("task")
	{
		T_foo bar(1);
		T_foo baz(2);
		auto  qux = bar + baz;
		auto  qvx = bar + 2.0;
		auto  qwx = 1.0 + baz;
		static_assert(same_q<T_foo, decltype(qux)>);
		static_assert(same_q<T_foo, decltype(qvx)>);
		static_assert(same_q<T_foo, decltype(qwx)>);
		TRUE_(3 == qux.head());
		TRUE_(3 == qvx.head());
		TRUE_(3 == qvx.head());

	}
}


///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
/***/
