#pragma once
#include "./any.hh"

#include "./operate.hh"




XTAL_ENV_(push)
namespace xtal::bond
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////

template <class T             >	XTAL_TYP_(new) seek_is                                         : logical_constant_t<0> {};
template <class U, auto  ...Ns>	XTAL_TYP_(new) seek_is    <std::integer_sequence<U  , Ns...>> : logical_constant_t<1> {};
template <         class ...Ts>	XTAL_TYP_(ask) seek_q =             (...and seek_is<Ts>{}());///<\brief Determines whether `Ts...` are `std::integer_sequence`s.
template <         int   ...Ns>	XTAL_TYP_(let) seek_in_t = std::integer_sequence<int, Ns...>  ;///<\brief Defines                        `std::integer_sequence<int, Ns...>`.


XTAL_VAL_(let) forward_seek_f = []<int ...Ns> (seek_in_t<Ns...>)
XTAL_0FN_(to) (seek_in_t<(Ns)...>{});
///<\brief   Reproduces `std::integer_sequence<int, Ns...>` from left-to-right.

XTAL_VAL_(let) reverse_seek_f = []<int ...Ns> (seek_in_t<Ns...>)
XTAL_0FN_(to) (seek_in_t<(sizeof...(Ns) - 1 - Ns)...>{});
///<\brief   Reproduces `std::integer_sequence<int, Ns...>` from right-to-left.


XTAL_VAL_(let) forward_seek_in_f = []<constant_q ...Ns> (Ns...)
XTAL_0FN_(to) (forward_seek_f(seek_in_t<(Ns{})...>{}));
///<\brief   Produces `std::integer_sequence<int, Ns...>` from left-to-right.

XTAL_VAL_(let) reverse_seek_in_f = []<constant_q ...Ns> (Ns...)
XTAL_0FN_(to) (reverse_seek_f(seek_in_t<(Ns{})...>{}));
///<\brief   Produces `std::integer_sequence<int, Ns...>` from right-to-left.


XTAL_VAL_(let) forward_seek_to_f = []<constant_q N_count> (N_count)
XTAL_0FN_(to) (forward_seek_f(std::make_integer_sequence<int, N_count{}>{}));
///<\brief   Generates `std::make_integer_sequence<int, N_count>` from lowest-to-highest.

XTAL_VAL_(let) reverse_seek_to_f = []<constant_q N_count> (N_count)
XTAL_0FN_(to) (reverse_seek_f(std::make_integer_sequence<int, N_count{}>{}));
///<\brief   Generates `std::make_integer_sequence<int, N_count>` from highest-to-lowest.

XTAL_VAL_(let) seek_to_f = []<constant_q N_counter> (N_counter)
XTAL_0FN -> decltype(auto) {
	XTAL_IF0
	XTAL_0IF (N_counter{} == 0) {return         seek_in_t           <            >{} ;}
	XTAL_0IF (N_counter{}  > 0) {return forward_seek_to_f(constant_t<+N_counter{}>{});}
	XTAL_0IF (N_counter{} <  0) {return reverse_seek_to_f(constant_t<-N_counter{}>{});}
};
///<\brief   Generates `std::make_integer_sequence<int, abs(N_counter)>` in the direction of `sgn(N_counter)`.

template <int N_counter> requires (0 <= N_counter) XTAL_TYP_(let) forward_seek_to_t = decltype(forward_seek_to_f(constant_t<N_counter>{}));
template <int N_counter> requires (0 <= N_counter) XTAL_TYP_(let) reverse_seek_to_t = decltype(reverse_seek_to_f(constant_t<N_counter>{}));
template <int N_counter>                           XTAL_TYP_(let)         seek_to_t = decltype(        seek_to_f(constant_t<N_counter>{}));


////////////////////////////////////////////////////////////////////////////////
#ifndef XTAL_DOC
template <         class ...Ts>  XTAL_TYP_(new) seek_front           {using type = void;};
template <class T, class ...Ts>  XTAL_TYP_(new) seek_front<T, Ts...> {using type = T   ;};
#endif
template <         class ...Ts>  XTAL_TYP_(let) seek_front_t = typename seek_front  <           Ts ...>::type; ///<\brief Produces the first  type within `Ts...`.
template <         auto  ...Ns>  XTAL_VAL_(let) seek_front_v =          seek_front_t<constant_t<Ns>...>{}();   ///<\brief Produces the first value within `Ns...`.

XTAL_VAL_(let) seek_front_f = []<class ...Ts> (Ts &&...ts)
XTAL_0FN_(to) (get<0>(std::tuple<Ts...>{XTAL_REF_(ts)...}));
///<\brief   Produces the first argument of `ts...`.

#ifndef XTAL_DOC
template <         class ...Ts>  XTAL_TYP_(new) seek_back;
template <class T             >  XTAL_TYP_(new) seek_back <T       >       {using type = T;};
template <class T, class ...Ts>  XTAL_TYP_(new) seek_back <T, Ts...>  : seek_back <Ts...> {};
#endif
template <         class ...Ts>  XTAL_TYP_(let) seek_back_t = typename seek_back <Ts...>::type;            ///<\brief Produces the  last  type within `Ts...`.
template <         auto  ...Ns>  XTAL_VAL_(let) seek_back_v =          seek_back_t<constant_t<Ns>...>{}(); ///<\brief Produces the  last value within `Ns...`.

XTAL_VAL_(let) seek_back_f = []<class ...Ts> (Ts &&...ts)
XTAL_0FN_(to) (get<sizeof...(Ts) - 1>(std::tuple<Ts...>{XTAL_REF_(ts)...}));
///<\brief   Produces the  last argument of `ts...`.

template <auto N>
XTAL_VAL_(let) seek_around_f = []<class ...Ts> (Ts &&...ts)
XTAL_0FN_(to) (get<modulo_v<sizeof...(Ts), N>>(std::tuple<Ts...>{XTAL_REF_(ts)...}));


////////////////////////////////////////////////////////////////////////////////
#ifndef XTAL_DOC
template <auto F,                   auto ...Ns>                      XTAL_TYP_(new) seek_extremum;
template <auto F, auto N0                     >                      XTAL_TYP_(new) seek_extremum<F, N0           > : constant_t<N0> {};
template <auto F, auto N0, auto N1, auto ...Ns> requires (F(N0, N1)) XTAL_TYP_(new) seek_extremum<F, N0, N1, Ns...> : seek_extremum<F, N0, Ns...> {};
template <auto F, auto N0, auto N1, auto ...Ns>                      XTAL_TYP_(new) seek_extremum<F, N0, N1, Ns...> : seek_extremum<F, N1, Ns...> {};
#endif

template <auto F, auto ...Ns> XTAL_VAL_(let) seek_extremum_v = seek_extremum<F, Ns...>{}();                                      ///<\brief Produces the lattice-join w.r.t. the binary-function `F`.
template <        auto ...Ns>	XTAL_VAL_(let) seek_minimum_v  = seek_extremum_v<[] (auto i, auto j) XTAL_0FN_(to) (i < j), Ns...>;///<\brief Produces the lower-most element in `Ns...`.
template <        auto ...Ns>	XTAL_VAL_(let) seek_maximum_v  = seek_extremum_v<[] (auto i, auto j) XTAL_0FN_(to) (i > j), Ns...>;///<\brief Produces the upper-most element in `Ns...`.


////////////////////////////////////////////////////////////////////////////////
#ifndef XTAL_DOC
template <              class ...Ts>  XTAL_TYP_(new) seek_constant;
template <              class ...Ts>  XTAL_TYP_(new) seek_constant                    {using type = void;};
template <constant_q T, class ...Ts>  XTAL_TYP_(new) seek_constant<T, Ts...>          {using type = T   ;};
template <class T,      class ...Ts>  XTAL_TYP_(new) seek_constant<T, Ts...> :  seek_constant<Ts...>    {};
#endif
template <              class ...Ts>  XTAL_TYP_(let) seek_constant_t = typename seek_constant<Ts...>::type; ///<\brief Produces the `constant_q`  type within `Ts...`.
template <              class ...Ts>  XTAL_VAL_(let) seek_constant_v = seek_constant_t<Ts...>{}();          ///<\brief Produces the `constant_q` value within `Ts...`.
template <              class ...Ts>  XTAL_TYP_(ask) seek_constant_q = complete_q<seek_constant_t<Ts...>>;  ///<\brief Determines whether a `constant_q` exists within `Ts...`.


////////////////////////////////////////////////////////////////////////////////
#ifndef XTAL_DOC
template <int  I, bool ...Ns>	XTAL_TYP_(new) seek_truth_;
template <int  I            >	XTAL_TYP_(new) seek_truth_<I              > : ordinal_constant_t<   -1       > {};
template <int  I, bool ...Ns>	XTAL_TYP_(new) seek_truth_<I,  true, Ns...> : ordinal_constant_t<    I       > {};
template <int  I, bool ...Ns>	XTAL_TYP_(new) seek_truth_<I, false, Ns...> : seek_truth_<1 + I, Ns...> {};
#endif

template <        bool ...Ns>	XTAL_TYP_(let) seek_truth   = seek_truth_<0, Ns...>;
template <        bool ...Ns>	XTAL_VAL_(let) seek_truth_v = seek_truth_<0, Ns...>{}();
///<\brief   Produces the index of `true` within `Ns...`.


////////////////////////////////////////////////////////////////////////////////

template <auto N, auto ...Ns>
XTAL_VAL_(let) seek_index_v = seek_truth_v<(N == Ns)...>;
///<\brief   Produces the index of `N` within `Ns...`.

#ifndef XTAL_DOC
template <auto ...Ns> requires some_v<Ns...>
struct seek_index
{
	static unsigned constexpr N_upper = seek_maximum_v<Ns...>;
	static unsigned constexpr N_lower = seek_minimum_v<Ns...>;
	//\
	static unsigned constexpr N_limit = 1U + N_upper - N_lower;
	static unsigned constexpr N_limit = 1U << std::bit_width(N_upper - N_lower);
	
	using  supertype = std::array<int, N_limit>;
	class       type : public supertype
	{
	public:// CONSTRUCT
	//	using supertype::supertype;
		XTAL_VAL_(delete) (type, noexcept=default)
//		XTAL_VAL_(create) (type, noexcept=default)
		XTAL_VAL_(move)   (type, noexcept=default)
		XTAL_VAL_(copy)   (type, noexcept=default)

		XTAL_VAL_(new,implicit)
		type()
		noexcept
		:	supertype{[]<auto ...I> (bond::seek_in_t<I...>)
			XTAL_0FN_(to) (supertype{(seek_index_v<I + N_lower, Ns...>)...})
				(bond::seek_to_t<N_limit>{})}
		{};

	public:// OPERATE
		template <integral_q I>
		XTAL_VAL_(return,inline,let)
		operator[](I i) const
		noexcept -> decltype(auto)
		{
			auto const j = xtd::signed_cast<int>(i) - N_lower;
			auto const k = 0 <= j and j < N_limit; assert(k);
			return supertype::operator[](k? j: 0);
		}
		
	};

};
#endif

template <auto ...Ns>
using    seek_index_t = typename seek_index<Ns...>::type;
///<\brief   Produces a map from the values of `Ns...` to their respective indicies.


////////////////////////////////////////////////////////////////////////////////
#ifndef XTAL_DOC
template <auto ...Ns> requires some_v<Ns...>
struct seek_value
{
	//\
	static unsigned constexpr N_limit = sizeof...(Ns);
	static unsigned constexpr N_limit = 1U << std::bit_width(sizeof...(Ns) - 1);
	
	using  supertype = std::array<int, N_limit>;
	class       type : public supertype
	{
	public:// CONSTRUCT
		XTAL_VAL_(delete) (type, noexcept=default)
//		XTAL_VAL_(create) (type, noexcept=default)
		XTAL_VAL_(move)   (type, noexcept=default)
		XTAL_VAL_(copy)   (type, noexcept=default)

		XTAL_VAL_(new,implicit)
		type()
		noexcept
		:	supertype{[]<auto ...I> (bond::seek_in_t<I...>)
			XTAL_0FN_(to) (supertype{Ns...})
				(bond::seek_to_t<N_limit>{})}
		{};

	};

};
#endif

template <auto ...Ns>
using    seek_value_t = typename seek_value<Ns...>::type;
///<\brief   Produces a map from the indicies of `Ns...` to their respective values.


////////////////////////////////////////////////////////////////////////////////

template        <int I= terminal_constant_v<int>, int ...Ns>
requires      same_v<I, terminal_constant_v<int>>
XTAL_VAL_(return,inline,let)
seek_expose_f(seek_in_t<Ns...>)
noexcept -> decltype(auto)
{
	XTAL_IF0
	XTAL_0IF (2 == sizeof...(Ns)) {return std::tuple <constant_t<Ns>...>{};}
	XTAL_0IF (2 != sizeof...(Ns)) {return std::pair  <constant_t<Ns>...>{};}
}
template        <int I= terminal_constant_v<int>, int ...Ns>
requires different_v<I, terminal_constant_v<int>>
XTAL_VAL_(return,inline,let)
seek_expose_f(seek_in_t<Ns...>)
noexcept -> decltype(auto)
{
	auto constexpr N_lim = sizeof...(Ns);
	auto constexpr N_ind = modulo_v<N_lim, I>;
	return get<N_ind>(seek_expose_f(seek_in_t<Ns...>{}));
}
///<\returns The `integer_sequence` as a `{tuple,pair}` of constants, or the constant at index `I` if supplied.
///<\note    May eventually be `fixed` and replaced by `repack`.
template <class N_, int I=terminal_constant_v<int>> XTAL_TYP_(let) seek_expose_t = XTAL_ALL_(seek_expose_f<I>(N_{}));
template <class N_, int I=terminal_constant_v<int>> XTAL_VAL_(let) seek_expose_v = seek_expose_t<N_, I>{};


template <template <auto ...> class T_>
XTAL_TYP_(new)
seek_impose
{
	template <class N_, size_type K, int ...Ns>
	struct  diatype : diatype<N_, K - 1, seek_expose_t<N_, K - 1>{}, Ns...> {};

	template <class N_,              int ...Ns>
	struct  diatype<N_, 0, Ns...> {using type = T_<Ns...>;};

	template <class N_>
	XTAL_TYP_(set) subtype = typename diatype<N_, N_::size()>::type;

};
///<\brief   Expands the `integer_sequence` passed to `subtype` using the template supplied.


////////////////////////////////////////////////////////////////////////////////

template <integral_q auto I>
XTAL_VAL_(let) seek_argument_f = []<class ...Xs> (Xs &&...xs)
XTAL_0FN_(to) (get<I>(std::tuple<Xs...>{XTAL_REF_(xs)...}));
///<\brief   Retrieves the indexed argument.

template <integral_q auto ...Ns>
XTAL_VAL_(let) seek_in_e = [] (auto const &f)
XTAL_0FN_(to) ([&] <int ...I>(seek_in_t<I...>)
	XTAL_0FN_(to) (..., f(constant_t<I>{})) (seek_in_t<Ns...> {}));
///<\brief   Invokes the function `f` with each index `Ns...`.

template <int N_counter=0, int N_onset=0>
XTAL_VAL_(let) seek_to_e = [] (auto const &f)
XTAL_0FN_(to) ([&] <int ...I>(seek_in_t<I...>)
	XTAL_0FN_(to) (..., f(constant_t<I + N_onset>{})) (seek_to_t<N_counter> {}));
///<\brief   Invokes the function `f` with each index from `N_onset` to `N_onset + N_count`.


///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////

XTAL_ENV_(pop)
