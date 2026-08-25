#pragma once
#include "./any.hh"
#include "./tab.hh"
#include "./compose.hh"




XTAL_ENV_(push)
namespace xtal::bond
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////

template <template <class ...> class ...Ks_>
struct tag : bond::compose<tag<Ks_>...>
{
};
template <template <class ...> class K_>
struct tag<K_>
{
	using superkind = tab<tag<K_>>;

	template <class S>
	class subtype : public compose_s<S, superkind>
	{
		using S_ = compose_s<S, superkind>;

	public:
		using S_::S_;

		struct taboo
		:	S_::taboo
		{
			template <class ...Xs>
			using hypertype = K_<Xs...>;

		};

	};
};
template <class ..._s>
struct tagged
{
	template <class T>
	using subtype = typename T::taboo::template hypertype<_s...>;

};


template <class T, template <class ...> class ...Ks_> concept       identify_tag_q =      identify_tab_q<T, tag<Ks_>...>;
template <class T, template <class ...> class ...Ks_> concept identify_fixed_tag_q = identify_fixed_tab_q<T, tag<Ks_>...>;
template <class T, template <class ...> class ...Ks_> concept       classify_tag_q =      classify_tab_q<T, tag<Ks_>...>;
template <class T, template <class ...> class ...Ks_> concept classify_fixed_tag_q = classify_fixed_tab_q<T, tag<Ks_>...>;

template <template <class ...> class K_, class ...Ts> concept       identify_tag_p =      identify_tab_p<tag<K_>, Ts...>;
template <template <class ...> class K_, class ...Ts> concept identify_fixed_tag_p = identify_fixed_tab_p<tag<K_>, Ts...>;
template <template <class ...> class K_, class ...Ts> concept       classify_tag_p =      classify_tab_p<tag<K_>, Ts...>;
template <template <class ...> class K_, class ...Ts> concept classify_fixed_tag_p = classify_fixed_tab_p<tag<K_>, Ts...>;


///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
