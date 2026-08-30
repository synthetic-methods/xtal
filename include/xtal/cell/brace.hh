#pragma once
#include "./any.hh"






XTAL_ENV_(push)
namespace xtal::cell
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////
/*!
\brief
Ties `Xs...` together as a tuple,
materializing any `rvalue`s or atomic `lvalue`s.
*/
template <class ...Xs> struct   brace;
template <class ...Xs> using    brace_t = confined_t<brace<Xs...>>;
template <class ..._s> concept  brace_q = bond::tagged_as_p<brace, _s...>;

//////////////////////////////////////////////////////////////////////////////////

XTAL_VAL_(let) brace_f = []<class ...Xs> (Xs &&...xs)
XTAL_0FN -> decltype(auto) {
	XTAL_IF0
	XTAL_0IF (un_v<0, objective_q<Xs>...>) {return brace_t<objective_t<Xs>...>{            XTAL_REF_(xs) ...};}
	XTAL_0IF (in_v<0, objective_q<Xs>...>) {return brace_t<objective_t<Xs>...>{objective_f(XTAL_REF_(xs))...};}
};


//////////////////////////////////////////////////////////////////////////////////

template <class ...Xs>
struct brace
{
	using superkind = bond::compose<bond::tag<brace>
	,	defer<bond::pack_t<xtd::decay_trivial_xvalue_t<Xs>...>>
	>;
	template <class S>
	class subtype : public bond::compose_s<S, superkind>
	{
		static_assert(any_q<S>);
		using S_ = bond::compose_s<S, superkind>;
		using H_ = typename S_::head_type;

	public:// CONSTRUCT
		using S_::S_;//NOTE: Inherited and respecialized!

		/*!
		\brief  	Initialize `arguments` using those provided.
		*/
		XTAL_VAL_(new,explicit)
		subtype(Xs &&...xs)
		noexcept
	//	requires make_p<H_, Xs...>
		:	S_{H_(XTAL_REF_(xs)...)}
		{}

	public:// ACCESS
		using S_::self;
		using S_::head;

		XTAL_FN4_(that) (subtype,
		XTAL_VAL_(return,inline,get) arguments,
			[] (auto &&o          ) XTAL_0FN_(to) (                          XTAL_REF_(o).head() ))

		XTAL_FN4_(that) (subtype, template <auto f>
		XTAL_VAL_(return,inline,get) arguments,
			[] (auto &&o          ) XTAL_0FN_(to) (std::apply(          f , XTAL_REF_(o).head())))

		XTAL_FN4_(then) (subtype,
		XTAL_VAL_(return,inline,get) arguments,
			[] (auto &&o, auto &&f) XTAL_0FN_(to) (std::apply(XTAL_REF_(f), XTAL_REF_(o).head())))

		XTAL_FN2_(to) (template <size_type ...Ns>
		XTAL_VAL_(return,inline,get)
		argument(), bond::pack_item_f<Ns...>(head()))

	};
	using type = confined_t<bond::compose_t<subtype>>;

};


///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
