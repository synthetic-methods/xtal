#pragma once
#include "../flow/any.hh"// `_retail`
#include "../flow/tag.hh"
#include "../flow/mask.hh"





XTAL_ENV_(push)
namespace xtal::occur
{/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////

namespace _retail = xtal::flow;
#include "./_entail.ii"
#include "./_detail.ii"


////////////////////////////////////////////////////////////////////////////////

/*!
\brief   Extends `flow::define` with message-attachment subdecorators.
*/
template <class T>
struct define
{
	using superkind = _retail::define<T>;

	template <class S>
	class subtype : public bond::compose_s<S, superkind>
	{
		static_assert(any_q<S>);
		using S_ = bond::compose_s<S, superkind>;

	public:
		using S_::S_;//NOTE: Inherited and respecialized!

		template <constant_q        U> XTAL_VAL_(new,explicit) subtype(U u) noexcept {assert(0 == u);};
	//	template <same_q<size_type> U> XTAL_VAL_(new,explicit) subtype(U u) noexcept {assert(0 == u);};

		/*!
		\brief  	Attaches `T` as a member of `this`.
		*/
		template <extent_type N_mask=1>
		struct attach
		{
			using superkind = bond::compose<flow::mask<N_mask>, defer<T>>;

			template <class R>
			class subtype : public bond::compose_s<R, superkind>
			{
				static_assert(cell::any_q<R>);
				using R_ = bond::compose_s<R, superkind>;
				using U_ = typename R_::head_type;
				static_assert(same_q<T, U_>);

			public:// CONSTRUCT
			//	using R_::R_;

				XTAL_VAL_(delete) (subtype, noexcept=default)
				XTAL_VAL_(create) (subtype, noexcept=default)
				XTAL_VAL_(move)   (subtype, noexcept=default)
				XTAL_VAL_(copy)   (subtype, noexcept=default)
				XTAL_VAL_(induce) (subtype, noexcept,subtype)
			//	XTAL_VAL_(reduce) (subtype, noexcept,S_)

				/*!
				\brief  	Constructs the `attach`ed message using its default,
				before `forward`ing the arguments to `this`.
				*/
				XTAL_VAL_(new,explicit)
				subtype(auto &&...oo)
				noexcept
				:	R_{U_{}, XTAL_REF_(oo)...}
				{}

			public:// ACCESS

				XTAL_FN4_(that) (R_, XTAL_VAL_(return,inline,implicit) operator U_,
					[] (auto &&o) XTAL_0FN_(to) (XTAL_REF_(o).head()))

			public:// FLOW

				template <signed N_ion>
				XTAL_VAL_(return,inline,let)
				fuse(auto &&o)
				noexcept -> signed
				{
					return R_::template fuse<N_ion>(XTAL_REF_(o));
				}

			};
		};
		/*!
		\brief  	Defines/`dispatch`es a value indicating whether `T` is non-zero.
		*/
		template <extent_type N_mask=1>
		struct clutch
		{
			using U_choke = inferred_t<bond::tab<clutch<N_mask>>, bond::seek_in_t<0, 1>>;

			using superkind = bond::compose<void
			,	typename U_choke::template dispatch<N_mask>
		//	,	attach<N_mask>
			>;
			template <flow::any_q R>
			class subtype : public bond::compose_s<R, superkind>
			{
				using R_ = bond::compose_s<R, superkind>;

			public:// CONSTRUCT
				using R_::R_;

			public:// FLOW
				template <signed N_ion>
				XTAL_VAL_(return,inline,let)
				flux(auto &&...oo)
				noexcept -> signed
				{
					return R_::template flux<N_ion>(XTAL_REF_(oo)...);
				}
				template <signed N_ion> requires in_v<N_ion, +1>
				XTAL_VAL_(return,inline,let)
				flux(same_q<T> auto &&t, auto &&...oo)
				noexcept -> signed
				{
					(void) R_::template flux<N_ion>(U_choke(0 != t.head()));
					return R_::template flux<N_ion>(XTAL_REF_(t), XTAL_REF_(oo)...);
				}

			};
		};
		/*!
		\brief  	Attaches `T` as a member of `this`, appending it to the arguments used to `deify` `method<auto ...>`.
		*/
		template <extent_type N_mask=1>
		struct dispatch
		{
			static_assert(integral_q<typename T::head_type>);

			using superkind = typename T::template attach<N_mask>;

			template <flow::any_q R>
			class subtype : public bond::compose_s<R, superkind>
			{
				using R_ = bond::compose_s<R, superkind>;

				static size_type constexpr A_size = T::cardinality();
				static size_type constexpr A_mask = A_size - one;

			public:// CONSTRUCT
				using R_::R_;

			public:// OPERATE
				using R_::self;
				using R_::head;

			protected:// DEIFY
			public:

				template <class ...Xs>
				XTAL_VAL_(return,inline,let)
				deify(constant_q auto ...Ns) const
				noexcept -> decltype(auto)
				{
					return deify(digest<Xs...>::template index<Ns...>::point);
				}
				template <class A>
				XTAL_VAL_(return,inline,let)
				deify(std::array<A, A_size> const &point) const
				noexcept -> decltype(auto)
				{
					//\
					auto i = static_cast<size_type>(head());
					auto i = static_cast<size_type>(R_::body_part);
					XTAL_IF0
					XTAL_0IF (1 == std::popcount(A_size)) {
						i &= A_mask;
					}
					XTAL_0IF (1 != std::popcount(A_size)) {
						i %= A_size;
						i += A_size;
						i %= A_size;
					}
					XTAL_IF1_(assume) (0 <= i and i < A_size);
					return R_::deify(point[i]);
				}

				template <class ...Xs>
				struct digest
				{
					using digested = typename R_::template digest<Xs...>;

					template <auto ...Ns>
					class index
					{
						template <auto    K > XTAL_VAL_(set) insize_v = static_cast<size_type>(K);
						template <auto    K > XTAL_VAL_(set) intent_v = static_cast<XTAL_ALL_(K)>(T{insize_v<K>});
						template <auto    K > XTAL_VAL_(set) intend_v = same_q<typename T::body_type, size_type>? intent_v<K>: K;
						template <auto    K > XTAL_VAL_(set) extend_v = digested::template index<Ns..., intend_v<K>>::point;
						template <auto ...Ks> XTAL_VAL_(set) expand_f(bond::seek_in_t<Ks...>)
						noexcept {return std::array{extend_v<Ks>...};}

					public:
						XTAL_VAL_(set) point = expand_f(bond::seek_to_t<A_size> {});
						using point_type = decltype(point);

					};
				};

			};
		};

		/*!
		\brief  	Uses the current `T` as the return value of `method`.
		*/
		template <extent_type N_mask=1>
		struct poll
		{
			using superkind = typename T::template attach<N_mask>;

			template <flow::any_q R>
			class subtype : public bond::compose_s<R, superkind>
			{
				using R_ = bond::compose_s<R, superkind>;

			public:
				using R_::R_;
				using R_::head;

				template <auto ...>
				XTAL_VAL_(return,inline,let)
				method() const
				{
					return head();
				}

			};
		};
		/*!
		\brief  	Attaches `T`, appending the instance to the arguments of `method`.
		*/
		template <extent_type N_mask=1>
		struct prefix
		{
			using superkind = typename T::template attach<N_mask>;

			template <class R>
			class subtype : public bond::compose_s<R, superkind>
			{
				using R_ = bond::compose_s<R, superkind>;

			public:// CONSTRUCT
				using R_::R_;

			public:// OPERATE

				/*/
				XTAL_FN2_(this) (R_, template <auto ...Ns>
				XTAL_VAL_(return,inline,let)
				method, method_f)

				template <auto ...Ns>
				XTAL_VAL_(return,inline,set)
				method_f(auto &r_, auto &&...oo)
				noexcept -> decltype(auto)
				requires
				XTAL_TRY_(to) (r_.template method<Ns...>
					(r_.template headed<T>(), XTAL_REF_(oo)...))
				/*/
				XTAL_FN2_(do) (template <auto ...Ns>
				XTAL_VAL_(return,inline,let)
				method(auto &&...oo),
				noexcept -> decltype(auto)
				requires XTAL_TRY_(to) (xtd::qualify_cast<R_>(*this).template method<Ns...>
					(xtd::qualify_cast<R_>(*this).template headed<T>(), XTAL_REF_(oo)...)))
				/***/

			};
		};
		/*!
		\brief  	Attaches `T`, appending the instance to the arguments of `method`.
		*/
		template <extent_type N_mask=1>
		struct suffix
		{
			using superkind = typename T::template attach<N_mask>;

			template <class R>
			class subtype : public bond::compose_s<R, superkind>
			{
				using R_ = bond::compose_s<R, superkind>;

			public:// CONSTRUCT
				using R_::R_;

			public:// OPERATE

				XTAL_FN2_(do) (template <auto ...Ns>
				XTAL_VAL_(return,inline,let)
				method(auto &&...oo),
				noexcept -> decltype(auto)
				requires XTAL_TRY_(to) (xtd::qualify_cast<R_>(*this).template method<Ns...>
					(XTAL_REF_(oo)..., xtd::qualify_cast<R_>(*this).template headed<T>())))

			};
		};

	};
};
/*!
\brief   Aliases `flow::refine`.
*/
template <class T>
struct refine
:	_retail::refine<T>
{
};


////////////////////////////////////////////////////////////////////////////////

/*!
\brief   Aliases `flow::defer`.
*/
template <class U>
struct defer
:	_retail::defer<U>
{
};
/*!
\brief   Aliases `flow::refer`.
*/
template <class U>
struct refer
:	_retail::refer<U>
{
};


///////////////////////////////////////////////////////////////////////////////
}/////////////////////////////////////////////////////////////////////////////
XTAL_ENV_(pop)
