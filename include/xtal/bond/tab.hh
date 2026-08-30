#pragma once
#include "./any.hh"






XTAL_ENV_(push)
namespace xtal::bond
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////
#ifndef XTAL_DOC
template <class T             >	using   tab_r = typename based_t<T>::taboo;
template <class T             >	using   tab_s = typename based_t<T>::taboo::hypotype;
template <class T             >	using   tab_t = typename based_t<T>::taboo::peritype;
template <         class ...Ts>	concept tab_q = requires {requires complete_q<tab_r<Ts>...>;};
#endif

////////////////////////////////////////////////////////////////////////////////
/*!
\brief
Tags `subtype` while preserving Standard Layout.

\details
Avoids the `sizeof` inflation that can occur with multiple-inheritance
(e.g. frustrated Empty Base Optimization).
*/
template <class ...Ks>
struct tab : bond::compose<tab<Ks>...>
{
};
template <class K>
struct tab<K>
{
	template <class S>
	class subtype : public bond::compose_s<S>
	{
		using S_ = bond::compose_s<S>;

	public:
		using S_::S_;

		struct taboo
		{
			using hypotype = S;
			using peritype = K;

		};

	};
	template <tab_q S>
	class subtype<S> : public S
	{
		using S_ = S;

	public:
		using S_::S_;

		struct taboo : tab_r<S>
		{
			using hypotype = S;
			using peritype = K;

		};

	};
};


////////////////////////////////////////////////////////////////////////////////

#ifndef XTAL_DOC
template <class T, class ...Ks>  struct  tabbed_is;
template <class K, class ...Ts>  struct  tabbed_as;
template <class K             >  struct  tabbed_by                  {using type = metaconstant_t<K>      ;};
template <class U, auto  N    >  struct  tabbed_by<        U   [N]> {using type = metaconstant_t<U>   [N];};
template <class U, auto  N    >  struct  tabbed_by<        U(&)[N]> {using type = metaconstant_t<U>(&)[N];};
template <         auto  N    >  struct  tabbed_by<null_type   [N]> {using type =         null_type   [N];};
template <         auto  N    >  struct  tabbed_by<null_type(&)[N]> {using type =         null_type(&)[N];};
template <class K             >  using   tabbed_by_t = typename tabbed_by<K>::type;
#endif
template <class T, class ...Ks>	concept tabbed_is_q = tabbed_is<based_t<T >,             based_t<Ks> ...>{}() ;///< Matches `T` with     consecutive `Ks...` in sequence.
template <class T, class ...Ks>	concept tabbed_as_q = tabbed_is<based_t<T >, tabbed_by_t<based_t<Ks>>...>{}() ;///< Matches `T` with non-consecutive `Ks...` in sequence.
template <class K, class ...Ts>	concept tabbed_is_p = (...and tabbed_is_q<Ts, K>);///< Matches all `Ts...` with     consecutive `K`.
template <class K, class ...Ts>	concept tabbed_as_p = (...and tabbed_as_q<Ts, K>);///< Matches all `Ts...` with non-consecutive `K`.
#ifndef XTAL_DOC
template <class T,                   class ...Ks>                                                  struct tabbed_is                            : std:: false_type {using type = void;};
template <class T,               same_q<T> ...Ks> requires same_q<T, Ks...>                        struct tabbed_is<T,                  Ks...> : std::  true_type {using type =    T;};
template <class T,   antecedent_q I, class ...Ks>                                                  struct tabbed_is<T,         I      , Ks...> : tabbed_is<      T ,                 Ks...> {};
template <class T,  intercedent_q I, class ...Ks>                                                  struct tabbed_is<T,         I      , Ks...> : tabbed_is<tab_s<T>, precedent_s<I>, Ks...> {};
template <tab_q T, metaconstant_q K, class ...Ks> requires different_q<tab_t<T>, typename K::type> struct tabbed_is<T,         K      , Ks...> : tabbed_is<tab_s<T>,             K,  Ks...> {};
template <tab_q T, metaconstant_q K, class ...Ks> requires      same_q<tab_t<T>, typename K::type> struct tabbed_is<T,         K      , Ks...> : tabbed_is<tab_s<T>,                 Ks...> {};
template <tab_q T,          different_q<T> ...Ks>                                                  struct tabbed_is<T,   tab_t<T>     , Ks...> : tabbed_is<tab_s<T>,                 Ks...> {};
template <class T, class U, auto  N, class ...Ks> requires in_v<N, fixed<T>::extent()>             struct tabbed_is<T,         U   [N], Ks...> : tabbed_is<      T , U,              Ks...> {};
template <class T, class U, auto  N, class ...Ks> requires in_v<N, fixed<T>::extent()>             struct tabbed_is<T,         U(&)[N], Ks...> : tabbed_is<      T , U,              Ks...> {};
template <class T,          auto  N, class ...Ks> requires in_v<N, fixed<T>::extent()>             struct tabbed_is<T, null_type   [N], Ks...> : tabbed_is<      T ,                 Ks...> {};
template <class T,          auto  N, class ...Ks> requires in_v<N, fixed<T>::extent()>             struct tabbed_is<T, null_type(&)[N], Ks...> : tabbed_is<      T ,                 Ks...> {};
#endif
template <class T,                   class ...Ks> using  tabbed_is_t = typename tabbed_is<T, Ks...>::type;///< Provides the type at the given path.
template <class K,                   class ...Ts> using  tabbed_as_t = typename tabbed_as<K, Ts...>::type;///< Provides the type at the given path fragment.


////////////////////////////////////////////////////////////////////////////////
#ifndef XTAL_DOC
template <                   class ..._s>	struct  tab_comparable;
template <                   class ..._s>	struct  tab_compatible;
template <                   class ..._s>	struct  tab_precedence;

template <                   class ..._s>	struct  tab_comparable              : std::negation<std::disjunction<logical_constant_t<tab_q<_s>>...>> {};
template <                   class ..._s>	struct  tab_compatible              : std::negation<std::disjunction<logical_constant_t<tab_q<_s>>...>> {};
template <class T,           class ..._s>	struct  tab_precedence<T, _s...>    : std::negation<std::disjunction<logical_constant_t<tab_q<_s>>...>> {};
template <                   tab_q ..._s>	struct  tab_comparable<      _s...> :                                             isotropic_t<tab_t<_s>...>  {};// `T == _s...`             (shallow)
template <                   tab_q ..._s>	struct  tab_compatible<      _s...> : std::conjunction<tab_comparable<_s...>, tab_compatible <tab_s<_s>...>> {};// `T == _s...`             (deep)
template <tab_q T, class  U             >	struct  tab_precedence<T, U       > : std::disjunction<tab_compatible<T, U >, tab_precedence <tab_s<T>, U>>  {};// `T >= U`                 (deep)
template <tab_q T, class  U, class ..._s>	struct  tab_precedence<T, U, _s...> : std::conjunction<tab_precedence<T, U >, tab_precedence <      U, _s ...>> {};// `T >= U`, `U >= _s...` (deep)
#endif
template <                   class ..._s>	concept tab_compatible_q =  same_q<_s...> or tab_compatible<based_t<_s>...>{}();///<\brief Determines whether `_s...` share all tabs.
template <                   class ..._s>	concept tab_comparable_q =                   tab_comparable<based_t<_s>...>{}();///<\brief Determines whether `_s...` share the top-most tab.
template <                   class ..._s>	concept tab_precedence_p =                   tab_precedence<based_t<_s>...>{}();///<\brief Determines whether `_s...` is in decreasing tab-order.
template <class T,           class ..._s>	concept tab_precedence_q =                   tab_precedence_p      <_s..., T>;
template <class T,           class ..._s>	concept tab_preference_p =                   requires {requires tab_precedence_p<tab_s<T>, _s...>;};///<\brief Determines whether `_s...` is in strictly-decreasing tab-order.
template <class T,           class ..._s>	concept tab_preference_q =                   requires {requires tab_precedence_p<_s..., tab_s<T>>;};


///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
