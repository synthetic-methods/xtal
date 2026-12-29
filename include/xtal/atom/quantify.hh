#pragma once
#include "./any.hh"
#include "./bundle.hh"





XTAL_ENV_(push)
namespace xtal::atom
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////
/*!
\brief   Extends `bundle` with component-wise operation.
\note    Abstract `quantity`.
*/

template <class          ...Us>	XTAL_TYP_(new)	quantify;
template <class          ...Us>	XTAL_TYP_(let)	quantify_t = typename quantify<Us...>::type;
template <class T, class ...Ks>	XTAL_TYP_(ask) quantify_q = bond::tagged_as_p<quantify_t, T    > and bond::tabbed_as_q<T, Ks...>;
template <class K, class ...Ts>	XTAL_TYP_(ask) quantify_p = bond::tagged_as_p<quantify_t, Ts...> and bond::tabbed_as_p<K, Ts...>;

XTAL_VAL_(let) quantify_f = []
XTAL_1FN_(call) (_detail::factory<quantify_t>::make);


////////////////////////////////////////////////////////////////////////////////

template <class U, auto  N, auto  ...Ns> struct   quantify<U   [N][Ns]...> : quantify<quantify_t<U[Ns]...>   [N]> {};
template <class U, auto  N, auto  ...Ns> struct   quantify<U(&)[N][Ns]...> : quantify<quantify_t<U[Ns]...>(&)[N]> {};


////////////////////////////////////////////////////////////////////////////////

template <class ...Us> requires un_v<bond::devise_condensed_p<          Us...>>
struct quantify<Us...> :             bond::devise_condensed_s<quantify, Us...>
{};

template <class ...Us>
struct quantify
{
	template <class T>
	using endotype = typename bundle<Us...>::template homotype<T>;

	template <class T>
	using holotype = bond::compose_s<endotype<T>
	,	bond::tag<quantify_t>
//	,	bond::devise_vaporized_s<quantify, Us...>
	>;
	template <class T>
	class homotype : public holotype<T>
	{
		using S_ = holotype<T>;
		using A_ = typename S_:: archetype;
		using V_ = typename S_::scale_type;
		using U_ = typename S_::value_type;
		using U0 = typename S_::template tuple_element<0>::type;

		using U_fit = bond::fit<U0>;
		using sigma_type = typename U_fit::sigma_type;
		using delta_type = typename U_fit::delta_type;

	public:// CONSTRUCT
		using S_::S_;

		using typename S_::value_type;
		using typename S_::scale_type;

	public:// OPERATE
		using S_::size;
		using S_::self;
		using S_::twin;

	protected:
		template <size_type I> XTAL_VAL_(return,inline,set) zip_get(         auto &&t) noexcept -> decltype(auto) {return                       (XTAL_REF_(t));}
		template <size_type I> XTAL_VAL_(return,inline,set) zip_got(         auto &&t) noexcept -> decltype(auto) {return             zip_get<I>(XTAL_REF_(t));}

		template <size_type I> XTAL_VAL_(return,inline,set) zip_get(bundle_q auto &&t) noexcept -> decltype(auto) requires XTAL_TRY_(to) (get<I>(XTAL_REF_(t)))
		template <size_type I> XTAL_VAL_(return,inline,set) zip_got(bundle_q auto &&t) noexcept -> decltype(auto) requires XTAL_TRY_(to) (got<I>(XTAL_REF_(t)))

	public:
	//	TODO: Implement `zip_*` for non-`constexpr` functions?
		/*!
		\brief  	Determines whether the operation `f` can be applied at the value-level.
		*/
		template <class U, auto f>
		XTAL_VAL_(set) zip_value_q = std::conditional_t<fixed_valued_q<A_>
			,	constant_t<un_v<0, requires (U_ u_, U u) {f(u_, u);}   >>
			,	constant_t<un_v<0, requires (U0 u_, U u) {f(u_, u);}   >>
		//	,	constant_t<un_v<0, requires (Us u_, U u) {f(u_, u);}...>>
		>{}();

		/*!
		\brief  	Evaluates `f` across       `ts[I]...`, returning the result.
		*/
		template <auto f, size_type I>
		XTAL_VAL_(return,inline,set)
		zip_from(         auto &&...ts)
		noexcept -> decltype(auto)
		{
			return f(                      zip_got<I>(XTAL_REF_(ts))...);
		}
		/*!
		\brief  	Evaluates `f` across `s[I], ts[I]...`.
		*/
		template <auto f, size_type I>
		XTAL_VAL_(mutate,inline,set)
		zip_into(auto &s, auto &&...ts)
		noexcept -> decltype(auto)
		{
			(void) f(get<I>(XTAL_REF_(s)), zip_get<I>(XTAL_REF_(ts))...);
			return s;
		}

		/*!
		\brief  	Evaluates `f` across       `ts[*]...`, returning the result.
		*/
		template <auto f>
		XTAL_VAL_(return,inline,set)
		zip_from(         auto &&...ts)
		noexcept -> decltype(auto)
		{
			return [&] <auto ...I>(bond::seek_in_t<I...>)
				XTAL_0FN_(to) (S_::form_f(zip_from<f, I>(   ts...)  ...)) (bond::seek_to_t<size> {});
		}
		/*!
		\brief  	Evaluates `f` across `s[*], ts[*]...`.
		*/
		template <auto f>
		XTAL_VAL_(mutate,inline,set)
		zip_into(auto &s, auto &&...ts)
		noexcept -> decltype(auto)
		{
			return [&] <auto ...I>(bond::seek_in_t<I...>)
				XTAL_0FN_(to) (           zip_into<f, I>(s, ts...), ... ) (bond::seek_to_t<size> {});
		}
		/*!
		\returns	This after applying the vector operation `f`.
		*/
		template <auto f>
		XTAL_VAL_(mutate,inline,let)
		zip_with(auto &&...ts)
		noexcept -> auto &
		{
			return zip_into<f>(self(), XTAL_REF_(ts)...);
		}

		/*!
		\returns	The reduction of `this` w.r.t. the binary operation `f`.
		*/
		template <auto f, int I=size - 1>
		XTAL_VAL_(return,inline,let)
		reduce() const
		{
			XTAL_IF0
			XTAL_0IF (0 == I) {return   get<I>(self())                     ;}
			XTAL_0IF (1 <= I) {return f(get<I>(self()), reduce<f, I - 1>());}
		}


		/*!
		\returns	The mutually inverse `lhs +/- rhs` scaled by `reflector<N_par>()`.
		*/
		template <int N_dir=1>
		XTAL_VAL_(inline,let)
		reflect()
		noexcept -> auto &
		requires fixed_valued_q<A_> and in_v<size, 2>
		{
			auto &x = self().template element<0>();
			auto &y = self().template element<1>();
			auto const u = x + y;
			auto const v = x - y;
			x = u;
			y = v;
			XTAL_IF0
			XTAL_0IF (0 <= N_dir) {x = u; y = v;}
			XTAL_0IF (N_dir <  0) {x = v; y = u;}
			return self();
		}
		template <int N_dir=1>
		XTAL_VAL_(return,inline,let)
		reflection() const
		noexcept -> auto
		requires fixed_valued_q<A_>
		{
			XTAL_IF0
			XTAL_0IF (0 <= N_dir) {return S_::form_f(sum<+N_dir>(), sum<-N_dir>());}
			XTAL_0IF (N_dir <  0) {return S_::form_f(sum<-N_dir>(), sum<+N_dir>());}
		}
		XTAL_VAL_(return,inline,let)
		reflection(constant_q auto const n) const
		noexcept -> decltype(auto)
		requires fixed_valued_q<A_>
		{
			return reflection<XTAL_ALL_(n){}>();
		}


	//	Scalar sum:
		template <int N_sgn=1>
		XTAL_VAL_(return,inline,let)
		sum() const
		noexcept -> auto
		{
			return sum<N_sgn>(scale_type{0});
		}
		template <int N_sgn=1>
		XTAL_VAL_(return,inline,let)
		sum(auto const &u) const
		noexcept -> auto
		{
			auto &s = self();

			if constexpr (0 < N_sgn) {
				return [&]<auto ...I> (bond::seek_in_t<I...>)
					XTAL_0FN_(to) (u +...+ get<I>(s))
				(bond::seek_to_t<size>{});
			}
			else {
				return [&]<auto ...I> (bond::seek_in_t<I...>)
					XTAL_0FN_(to) (u +...+ (scale_type{sigpar_v<I>}*get<I>(s)))
				(bond::seek_to_t<size>{});
			}
		}

	//	Scalar product:
		template <int N_sgn=1>
		XTAL_VAL_(return,inline,let)
		product() const
		noexcept -> auto
		{
			return product<N_sgn>(scale_type{0});
		}
		template <int N_sgn=1>
		XTAL_VAL_(return,inline,let)
		product(auto u) const
		noexcept -> auto
		requires in_v<requires (value_type v) {v += u;}>
		{
			auto &s = self();

			bond::seek_to_e<size>([&]<constant_q I> (I)
			XTAL_0FN -> void {
				sigma_type constexpr  i{I{}};
				scale_type constexpr _1{sigpar_v<i>};
				auto const &v = get<I>(s);
				XTAL_IF0
				XTAL_0IF (0 < N_sgn) {u = xtd::plus_multiplies{}(XTAL_MOV_(u),    v, v);}
				XTAL_0IF (N_sgn < 0) {u = xtd::plus_multiplies{}(XTAL_MOV_(u), _1*v, v);}
			});

			return u;
		}
		template <int N_sgn=1> requires fixed_valued_q<A_>
		XTAL_VAL_(return,inline,let)
		product(auto &&t) const
		noexcept -> auto
		requires un_v<requires (value_type v) {v += t;}> and fixed_shaped_q<decltype(t), S_>
		{
			auto &s = self();
			value_type u{0};

			bond::seek_to_e<size>([&, this]<constant_q I> (I)
			XTAL_0FN -> void {
				sigma_type constexpr  i{I{}};
				scale_type constexpr _1{sigpar_v<i>};
				XTAL_IF0
				XTAL_0IF (0 < N_sgn) {u = xtd::plus_multiplies{}(XTAL_MOV_(u),    get<i>(s), get<i>(t));}
				XTAL_0IF (N_sgn < 0) {u = xtd::plus_multiplies{}(XTAL_MOV_(u), _1*get<i>(s), get<i>(t));}
			});

			return u;
		}


	//	Vector comparison (performed component-wise):

		XTAL_VAL_(return,inline,met)
		operator <=> (homotype const &s, homotype const &t)
		noexcept -> auto
		requires simplex_variable_q<U_>
		{
			return ordering_f([&]<auto ...I> (bond::seek_in_t<I...>)
				XTAL_0FN_(to) (disordering_f()|...|disordering_f(get<I>(s) - get<I>(t)))
			(bond::seek_to_t<size>{}));
		}

	//	Vector reflection (performed component-wise):

		template <int N_ind=-1>
		XTAL_VAL_(inline,let)
		negate()
		noexcept -> auto &
		{
			XTAL_IF0
			XTAL_0IF (N_ind <  0) {
				return zip_with<[] (auto &x) XTAL_0FN_(to) (x = -XTAL_MOV_(x))>();
			}
			XTAL_0IF (0 <= N_ind) {
				get<N_ind>(self()) = -XTAL_MOV_(get<N_ind>(self()));
				return self();
			}
		}
		template <int N_ind=-1>
		XTAL_VAL_(inline,let)
		negated()
		noexcept -> auto
		{
			return twin().template negate<N_ind>();
		}

		XTAL_VAL_(return,inline,get) operator + () const noexcept                               {return                                                            self() ;}
		XTAL_VAL_(return,inline,get) operator - () const noexcept requires requires (U_ u) {-u;}{return zip_from<[] (           auto const &u) XTAL_0FN_(to) (-u)>(self());}
		XTAL_VAL_(return,inline,get) operator ~ () const noexcept requires requires (U_ u) {~u;}{return zip_from<[] (integral_q auto const &u) XTAL_0FN_(to) (~u)>(self());}

	//	TODO: Restrict scalar-distribution to multiplicative/conjunctive operations?

	protected:
		/*!
		\internal
		The purpose of the different `operator` implementations is to handle
		`bundle_revalued_q`s, which have different `initializer_t`s and `value_type`s.

		It's safer to assign the result of the binary operator via `zip_from` (using `got`/`coelement`),
		than to use apply the assignment directly via `zip_with` (using `get` for both `self()` and the arguments).
		*/
		/**/
		template <class W>
		XTAL_VAL_(mutate,inline,get)
		div1_(W const &w)
		noexcept
		{
			if constexpr (real_q<V_>) {return zip_with<[] (auto &x, auto const &y) XTAL_0FN_(do) (x *=y)>(V_{one}/w);}
			else                      {return zip_with<[] (auto &x, auto const &y) XTAL_0FN_(do) (x /=y)>(        w);}
		}
		/***/
		template <class W> XTAL_VAL_(mutate,inline,get)  mul1_(W const &w)       noexcept requires bundle_revalued_q<T> {auto &s = self(); s = mul2_(w); return s;}
		template <class W> XTAL_VAL_(mutate,inline,get)  div1_(W const &w)       noexcept requires bundle_revalued_q<T> {auto &s = self(); s = div2_(w); return s;}
		template <class W> XTAL_VAL_(mutate,inline,get)  add1_(W const &w)       noexcept requires bundle_revalued_q<T> {auto &s = self(); s = add2_(w); return s;}
		template <class W> XTAL_VAL_(mutate,inline,get)  sub1_(W const &w)       noexcept requires bundle_revalued_q<T> {auto &s = self(); s = sub2_(w); return s;}
		template <class W> XTAL_VAL_(mutate,inline,get)  mul1_(W const &w)       noexcept {return zip_with<[] (auto       &x, auto const &y) XTAL_0FN_(do) (x *=y)>(w);}
	//	template <class W> XTAL_VAL_(mutate,inline,get)  div1_(W const &w)       noexcept {return zip_with<[] (auto       &x, auto const &y) XTAL_0FN_(do) (x /=y)>(w);}
		template <class W> XTAL_VAL_(mutate,inline,get)  add1_(W const &w)       noexcept {return zip_with<[] (auto       &x, auto const &y) XTAL_0FN_(do) (x +=y)>(w);}
		template <class W> XTAL_VAL_(mutate,inline,get)  sub1_(W const &w)       noexcept {return zip_with<[] (auto       &x, auto const &y) XTAL_0FN_(do) (x -=y)>(w);}
		template <class W> XTAL_VAL_(return,inline,let) _mul2 (W const &w) const noexcept {return zip_from<[] (auto const &x, auto const &y) XTAL_0FN_(to) (x * y)>(w, self());}
		template <class W> XTAL_VAL_(return,inline,let) _div2 (W const &w) const noexcept {return zip_from<[] (auto const &x, auto const &y) XTAL_0FN_(to) (x / y)>(w, self());}
		template <class W> XTAL_VAL_(return,inline,let) _add2 (W const &w) const noexcept {return zip_from<[] (auto const &x, auto const &y) XTAL_0FN_(to) (x + y)>(w, self());}
		template <class W> XTAL_VAL_(return,inline,let) _sub2 (W const &w) const noexcept {return zip_from<[] (auto const &x, auto const &y) XTAL_0FN_(to) (x - y)>(w, self());}
		template <class W> XTAL_VAL_(return,inline,let)  mul2_(W const &w) const noexcept {return zip_from<[] (auto const &x, auto const &y) XTAL_0FN_(to) (x * y)>(self(), w);}
		template <class W> XTAL_VAL_(return,inline,let)  div2_(W const &w) const noexcept {return zip_from<[] (auto const &x, auto const &y) XTAL_0FN_(to) (x / y)>(self(), w);}
		template <class W> XTAL_VAL_(return,inline,let)  add2_(W const &w) const noexcept {return zip_from<[] (auto const &x, auto const &y) XTAL_0FN_(to) (x + y)>(self(), w);}
		template <class W> XTAL_VAL_(return,inline,let)  sub2_(W const &w) const noexcept {return zip_from<[] (auto const &x, auto const &y) XTAL_0FN_(to) (x - y)>(self(), w);}

	public:
		template <class U> XTAL_VAL_(return,inline,met) operator * (U const &u, homotype const &s) noexcept requires bond::tab_preference_p<T, U> and in_v<zip_value_q<U, [] (auto &u_, auto const &u) XTAL_0FN_(if) (u_ *= u)>> {return s. mul2_(u);}
		template <class U> XTAL_VAL_(return,inline,met) operator / (U const &u, homotype const &s) noexcept requires bond::tab_preference_p<T, U> and in_v<zip_value_q<U, [] (auto &u_, auto const &u) XTAL_0FN_(if) (u_ /= u)>> {return s._div2 (u);}
		template <class U> XTAL_VAL_(return,inline,met) operator + (U const &u, homotype const &s) noexcept requires bond::tab_preference_p<T, U> and in_v<zip_value_q<U, [] (auto &u_, auto const &u) XTAL_0FN_(if) (u_ += u)>> {return s. add2_(u);}
		template <class U> XTAL_VAL_(return,inline,met) operator - (U const &u, homotype const &s) noexcept requires bond::tab_preference_p<T, U> and in_v<zip_value_q<U, [] (auto &u_, auto const &u) XTAL_0FN_(if) (u_ -= u)>> {return s._sub2 (u);}
		template <class U> XTAL_VAL_(return,inline,let) operator * (U const &u)              const noexcept requires bond::tab_preference_p<T, U> and in_v<zip_value_q<U, [] (auto &u_, auto const &u) XTAL_0FN_(if) (u_ *= u)>> {return    mul2_(u);}
		template <class U> XTAL_VAL_(return,inline,let) operator / (U const &u)              const noexcept requires bond::tab_preference_p<T, U> and in_v<zip_value_q<U, [] (auto &u_, auto const &u) XTAL_0FN_(if) (u_ /= u)>> {return    div2_(u);}
		template <class U> XTAL_VAL_(return,inline,let) operator + (U const &u)              const noexcept requires bond::tab_preference_p<T, U> and in_v<zip_value_q<U, [] (auto &u_, auto const &u) XTAL_0FN_(if) (u_ += u)>> {return    add2_(u);}
		template <class U> XTAL_VAL_(return,inline,let) operator - (U const &u)              const noexcept requires bond::tab_preference_p<T, U> and in_v<zip_value_q<U, [] (auto &u_, auto const &u) XTAL_0FN_(if) (u_ -= u)>> {return    sub2_(u);}
		template <class U> XTAL_VAL_(mutate,inline,get) operator *=(U const &u)                    noexcept requires bond::tab_preference_p<T, U> and in_v<zip_value_q<U, [] (auto &u_, auto const &u) XTAL_0FN_(if) (u_ *= u)>> {return    mul1_(u);}
		template <class U> XTAL_VAL_(mutate,inline,get) operator /=(U const &u)                    noexcept requires bond::tab_preference_p<T, U> and in_v<zip_value_q<U, [] (auto &u_, auto const &u) XTAL_0FN_(if) (u_ /= u)>> {return    div1_(u);}
		template <class U> XTAL_VAL_(mutate,inline,get) operator +=(U const &u)                    noexcept requires bond::tab_preference_p<T, U> and in_v<zip_value_q<U, [] (auto &u_, auto const &u) XTAL_0FN_(if) (u_ += u)>> {return    add1_(u);}
		template <class U> XTAL_VAL_(mutate,inline,get) operator -=(U const &u)                    noexcept requires bond::tab_preference_p<T, U> and in_v<zip_value_q<U, [] (auto &u_, auto const &u) XTAL_0FN_(if) (u_ -= u)>> {return    sub1_(u);}

	};
	using type = bond::derive_t<homotype>;

};


////////////////////////////////////////////////////////////////////////////////

template <xtd::named_operation ...Us>
struct quantify<Us...> : bond::compose<quantify<Us>...>
{};

template <xtd::named_operation U>
struct quantify<U> : bond::compose<>
{};

template <>
struct quantify<xtd::plus<>>
{
	template <class S>
	class subtype : public S
	{
		using S_ = S;
		using A_ = typename S_:: archetype;
		using T_ = typename S_:: self_type;
		using U_ = typename S_::value_type;

	public:// CONSTRUCT
		using S_::S_;

	public:// OPERATE
		using S_::self;
		using S_::operator+; using S_::operator+=;
		using S_::operator-; using S_::operator-=;

		XTAL_VAL_(return,inline,get) operator + (bond::tab_preference_p<T_> auto const &w) const noexcept requires quantify_q<decltype(w)> {return    w + self();}
		XTAL_VAL_(return,inline,get) operator + (bond::tab_precedence_q<T_> auto const &w) const noexcept requires quantify_q<decltype(w)> {return    S_::add2_(w);}
		XTAL_VAL_(return,inline,get) operator - (bond::tab_precedence_q<T_> auto const &w) const noexcept requires quantify_q<decltype(w)> {return    S_::sub2_(w);}
		XTAL_VAL_(mutate,inline,get) operator +=(bond::tab_precedence_q<T_> auto const &w)       noexcept requires quantify_q<decltype(w)> {return    S_::add1_(w);}
		XTAL_VAL_(mutate,inline,get) operator -=(bond::tab_precedence_q<T_> auto const &w)       noexcept requires quantify_q<decltype(w)> {return    S_::sub1_(w);}
		XTAL_VAL_(mutate,inline,get) operator +=(std ::initializer_list<U_>             w)       noexcept requires fixed_valued_q<A_>      {return self() += T_(w);}
		XTAL_VAL_(mutate,inline,get) operator -=(std ::initializer_list<U_>             w)       noexcept requires fixed_valued_q<A_>      {return self() -= T_(w);}
		/*!
		\returns	The reduction of `self` w.r.t. multiplication.
		*/
		XTAL_VAL_(return,inline,let)
		crush() const
		noexcept -> auto
		{
			return S_::template reduce<xtd::plus<>{}>();
		}

	};
};
template <>
struct quantify<xtd::multiplies<>>
{
	template <class S>
	class subtype : public S
	{
		using S_ = S;
		using A_ = typename S_:: archetype;
		using T_ = typename S_:: self_type;
		using U_ = typename S_::value_type;

	public:// CONSTRUCT
		using S_::S_;

	public:// OPERATE
		using S_::self;
		using S_::operator*; using S_::operator*=;
		using S_::operator/; using S_::operator/=;

		XTAL_VAL_(return,inline,get) operator * (bond::tab_preference_p<T_> auto const &w) const noexcept requires quantify_q<decltype(w)> {return    w * self();}
		XTAL_VAL_(return,inline,get) operator * (bond::tab_precedence_q<T_> auto const &w) const noexcept requires quantify_q<decltype(w)> {return    S_::mul2_(w);}
		XTAL_VAL_(return,inline,get) operator / (bond::tab_precedence_q<T_> auto const &w) const noexcept requires quantify_q<decltype(w)> {return    S_::div2_(w);}
		XTAL_VAL_(mutate,inline,get) operator *=(bond::tab_precedence_q<T_> auto const &w)       noexcept requires quantify_q<decltype(w)> {return    S_::mul1_(w);}
		XTAL_VAL_(mutate,inline,get) operator /=(bond::tab_precedence_q<T_> auto const &w)       noexcept requires quantify_q<decltype(w)> {return    S_::div1_(w);}
		XTAL_VAL_(mutate,inline,get) operator *=(std ::initializer_list<U_>             w)       noexcept requires fixed_valued_q<A_>      {return self() *= T_(w);}
		XTAL_VAL_(mutate,inline,get) operator /=(std ::initializer_list<U_>             w)       noexcept requires fixed_valued_q<A_>      {return self() /= T_(w);}
		/*!
		\returns	The reduction of `self` w.r.t. multiplication.
		*/
		XTAL_VAL_(return,inline,let)
		crush() const
		noexcept -> auto
		{
			return S_::template reduce<xtd::multiplies<>{}>();
		}

	};
};
/*/// Already expanded!
template <>
struct quantify<xtd::plus_multiplies<>>
:	bond::compose<quantify<xtd::plus<>>, quantify<xtd::multiplies<>>>
{};
/***/

///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
