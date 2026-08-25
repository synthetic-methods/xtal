#pragma once
#include "./any.hh"

#include "../cell/header.hh"




XTAL_ENV_(push)
namespace xtal::flow
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
/*!
\brief
Insulated `cell::header` used to prefix `assignment`.

\details
Used as a wrapper to associate values of the underlying type,
triggering re`flux` when matching messages are received.

\see `occur::stage` for handling.
*/
template <class ..._s>	struct  assign;
template <class ..._s>	using   assign_s = bond::compose_s<let_t< _s...>, assign<>>;
template <class ..._s>	concept assign_q = bond::identify_tag_p<assign_s, _s...>;
template <           >	struct  assign<> : cell::header<bond::tag<assign_s>> {};


////////////////////////////////////////////////////////////////////////////////

XTAL_VAL_(let) assign_f = []<class ...Us> (Us &&...us)
XTAL_0FN_(to) (assign_s<based_t<Us>...>(XTAL_REF_(us)...));

template <class U, class T>
concept assigning_p = assign_q<T> and
	requires {requires xtd::fungible_with<U, typename based_t<T>::tail_type>;};

template <class T, class ...Us>
concept assigning_q = (...and assigning_p<Us, T>);


///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
