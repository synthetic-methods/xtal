#pragma once
#include "./any.cc"

#include "../atom/bundle.hh"
#include "../atom/quantity.hh"


#include "./devise.hh"
XTAL_ENV_(push)
namespace xtal::bond::_test
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////

static_assert(std::same_as<atom::bundle_t<int   [1]>, bond::devise_condensed_s<atom::bundle_t, int         >>);
static_assert(                                    not bond::devise_condensed_p<                int         > );
static_assert(                                        bond::devise_condensed_p<                int   [1]>    );

static_assert(std::same_as<atom::bundle_t<int(&)[1]>, bond::devise_condensed_s<atom::bundle_t, int &       >>);
static_assert(                                    not bond::devise_condensed_p<                int &       > );
static_assert(                                        bond::devise_condensed_p<                int(&)[1]>    );


static_assert(std::same_as<atom::bundle_t<int   [2]>, bond::devise_condensed_s<atom::bundle_t, int  , int  >>);
static_assert(                                    not bond::devise_condensed_p<                int  , int  > );
static_assert(                                        bond::devise_condensed_p<                int   [2]>    );

static_assert(std::same_as<atom::bundle_t<int(&)[2]>, bond::devise_condensed_s<atom::bundle_t, int &, int &>>);
static_assert(                                    not bond::devise_condensed_p<                int &, int &> );
static_assert(                                        bond::devise_condensed_p<                int(&)[2]>    );


static_assert(std::same_as<atom::bundle_t<int   [3]>, bond::devise_condensed_s<atom::bundle_t, int   [2], int  >>);
static_assert(                                    not bond::devise_condensed_p<                int   [2], int  > );

static_assert(std::same_as<atom::bundle_t<int(&)[3]>, bond::devise_condensed_s<atom::bundle_t, int(&)[2], int &>>);
static_assert(                                    not bond::devise_condensed_p<                int(&)[2], int &> );


static_assert(std::same_as<atom::bundle_t<int   [3]>, bond::devise_condensed_s<atom::bundle_t, int, int, int  >>);
static_assert(                                    not bond::devise_condensed_p<                int, int, int  > );

static_assert(std::same_as<atom::bundle_t<int(&)[3]>, bond::devise_condensed_s<atom::bundle_t, int &, int &, int &>>);
static_assert(                                    not bond::devise_condensed_p<                int &, int &, int &> );


////////////////////////////////////////////////////////////////////////////////
/*/
TAG_("devise")
{
	TRY_("task")
	{
		TRUE_(true);

	}
}
/***/

///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
