#pragma once
#include "./any.hh"

#include "./tab.hh"




XTAL_ENV_(push)
namespace xtal::flow
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////
/*!
\brief
Duplicates the `concept`s from `bond::tag`.
*/
template <class T, template <class ...> class ...Ks_> concept       identify_tag_q = bond::       identify_tag_q<T, Ks_...>;
template <class T, template <class ...> class ...Ks_> concept identify_fixed_tag_q = bond:: identify_fixed_tag_q<T, Ks_...>;
template <class T, template <class ...> class ...Ks_> concept       classify_tag_q = bond::       classify_tag_q<T, Ks_...>;
template <class T, template <class ...> class ...Ks_> concept classify_fixed_tag_q = bond:: classify_fixed_tag_q<T, Ks_...>;

template <template <class ...> class K_, class ...Ts> concept       identify_tag_p = bond::       identify_tag_p<K_, Ts...>;
template <template <class ...> class K_, class ...Ts> concept identify_fixed_tag_p = bond:: identify_fixed_tag_p<K_, Ts...>;
template <template <class ...> class K_, class ...Ts> concept       classify_tag_p = bond::       classify_tag_p<K_, Ts...>;
template <template <class ...> class K_, class ...Ts> concept classify_fixed_tag_p = bond:: classify_fixed_tag_p<K_, Ts...>;


//////////////////////////////////////////////////////////////////////////////////
/*!
\brief
Provides conversion from `bond::tab_compatible_q` types when `fuse`d.

\details
Adaptation of `flow::tab` to `class`-based templates.
*/
template <template <class ...> class ..._s>
struct tag
:	tab<bond::tag<_s...>>
{
};


///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
