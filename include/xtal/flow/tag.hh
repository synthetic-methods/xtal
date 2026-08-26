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
template <class T, template <class ...> class ...Ks_> concept tagged_is_q = bond::tagged_is_q<T, Ks_...>;
template <class T, template <class ...> class ...Ks_> concept tagged_as_q = bond::tagged_as_q<T, Ks_...>;

template <template <class ...> class K_, class ...Ts> concept tagged_is_p = bond::tagged_is_p<K_, Ts...>;
template <template <class ...> class K_, class ...Ts> concept tagged_as_p = bond::tagged_as_p<K_, Ts...>;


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
