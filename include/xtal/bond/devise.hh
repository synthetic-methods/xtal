#pragma once
#include "./any.hh"

#include "./seek.hh"




XTAL_ENV_(push)
namespace xtal::bond
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////
/*!
\brief   Removes `incomplete_q<Us...>` before applying `_t`.
*/
template <template <class ...> class _t=std::tuple>
struct  devise;


////////////////////////////////////////////////////////////////////////////////

template <template <class ...> class _t>
struct devise
{
private:
	union _;

public:
	template <class        T,  class ...Us>
	struct	forwarded_
	:			forwarded_<   Us..., T> {};

	template <                 class ...Us>
	struct	forwarded_<_, Us...   > {using type = _t<Us...>;};

	template <class ...Us> using forwarded   =          forwarded_<Us..., _>;
	template <class ...Us> using forwarded_t = typename forwarded_<Us..., _>::type;

public:
	template <class        T,  class ...Us>
	struct	compacted_
	:			compacted_<   Us..., T> {};

	template <                 class ...Us>
	struct	compacted_<_, Us...   >
	:			forwarded_<_, Us...   > {};

	template <incomplete_q T, class ...Us>
	struct	compacted_<T, Us...   >
	:			compacted_<   Us...   > {};

	template <class ...Us> using compacted   =          compacted_<Us..., _>;
	template <class ...Us> using compacted_t = typename compacted_<Us..., _>::type;

public:
	template <class T,                    class ...Us>
	struct	condensed_
	:			condensed_<   Us..., T> {};

	template <                            class ...Us>
	struct	condensed_<_, Us...   >
	:			forwarded_<_, Us...   > {};

	template <complete_q T,               class ...Us>
	requires xtd::unranked<T> and incomplete_q<Us...>
	struct	condensed_<T, Us...   >
	:			condensed_<   Us..., xtd::disqualify_t<T, T, 1>> {};

	template <complete_q T, complete_q U, class ...Us>
	requires xtd::ranked_zero <T, U> and std::same_as<T, U>
	struct	condensed_<T, U, Us...>
	:			condensed_<xtd::disqualify_t<T, T, 2>, Us...> {};
	
	template <complete_q T, complete_q U, class ...Us>
	requires xtd::ranked_equal<T, U> and std::same_as<xtd::subscript_t<T>, xtd::subscript_t<U>>
	struct	condensed_<T, U, Us...>
	:			condensed_<xtd::disqualify_t<T, xtd::subscript_t<T>, xtd::remove_extent_v<T, U>>, Us...> {};

	template <complete_q T, complete_q U, class ...Us>
	requires xtd::ranked_above<T, U> and std::same_as<T, xtd::subscript_t<U>>
	struct	condensed_<             T       , U, Us...>
	:			condensed_<xtd::disqualify_t<T, T, 1>, U, Us...> {};
	
	template <complete_q T, complete_q U, class ...Us>
	requires xtd::ranked_below<T, U> and std::same_as<xtd::subscript_t<T>, U>
	struct	condensed_<T,              U       , Us...>
	:			condensed_<T, xtd::disqualify_t<U, U, 1>, Us...> {};
	
	template <class ...Us> using condensed   =          condensed_<Us..., _>;
	template <class ...Us> using condensed_t = typename condensed_<Us..., _>::type;

public:
	template <                              class ...Us>
	struct	condemned_
	:	      devise<devise<_t>::template condensed>::template compacted<Us...> {};

	template <class ...Us> using condemned   =          condemned_<Us..., _>;
	template <class ...Us> using condemned_t = typename condemned_<Us..., _>::type;

public:
	template <                              class ...Us>
	struct	collapsed_
	:	      devise<devise<_t>::template compacted>::template condensed<Us...> {};

	template <class ...Us> using collapsed   =          collapsed_<Us..., _>;
	template <class ...Us> using collapsed_t = typename collapsed_<Us..., _>::type;

};
template <template <class ...> class Y_, class ...Us> XTAL_TYP_(let) devise_compacted_s = typename devise<Y_        >::template     compacted_t<Us...>;
template <template <class ...> class Y_, class ...Us> XTAL_TYP_(let) devise_condensed_s = typename devise<Y_        >::template     condensed_t<Us...>;
template <template <class ...> class Y_, class ...Us> XTAL_TYP_(let) devise_condemned_s = typename devise<Y_        >::template     condemned_t<Us...>;
template <template <class ...> class Y_, class ...Us> XTAL_TYP_(let) devise_collapsed_s = typename devise<Y_        >::template     collapsed_t<Us...>;
template <                               class ...Us> XTAL_TYP_(let) devise_compacted_t = typename devise<std::tuple>::template     compacted_t<Us...>;
template <                               class ...Us> XTAL_TYP_(let) devise_condensed_t = typename devise<std::tuple>::template     condensed_t<Us...>;
template <                               class ...Us> XTAL_TYP_(let) devise_condemned_t = typename devise<std::tuple>::template     condemned_t<Us...>;
template <                               class ...Us> XTAL_TYP_(let) devise_collapsed_t = typename devise<std::tuple>::template     collapsed_t<Us...>;
template <                               class ...Us> XTAL_TYP_(ask) devise_compacted_p =          same_q<std::tuple<Us...>, devise_compacted_t<Us...>>;
template <                               class ...Us> XTAL_TYP_(ask) devise_condensed_p =          same_q<std::tuple<Us...>, devise_condensed_t<Us...>>;
template <                               class ...Us> XTAL_TYP_(ask) devise_condemned_p =          same_q<std::tuple<Us...>, devise_condemned_t<Us...>>;
template <                               class ...Us> XTAL_TYP_(ask) devise_collapsed_p =          same_q<std::tuple<Us...>, devise_collapsed_t<Us...>>;


////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
