// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/memory/reference/sharedref.md

#ifndef QOR_PP_H_SHAREDREF
#define QOR_PP_H_SHAREDREF

#include <functional>

#define qor_shared )(
#define qor_unlocked ).Unlock()(

namespace qor{

	template< class T > class Ref;
	template< typename T> void internal_del_ref(T* p);

	namespace detail
	{
        template< typename R, bool bValue >
        struct AllocateOnlyConcreteTypesFunctor
        {
            template< typename... _p >
            inline static R* Allocate(size_t /*count*/, _p&&... /*p1*/)
            {
                return nullptr;
            }
        };

        template< typename R >
        struct AllocateOnlyConcreteTypesFunctor<R, false>
        {
            template< typename... _p >
            inline static R* Allocate(size_t count, _p&&... p1)
            {
                return allocator_of<R>::type::template Allocate<R>(count, std::forward<_p>(p1)...);
            }
        };

		template< typename Lock_t >
		struct LockIsRealInternal
		{
			typedef std::true_type type;
		};

		template<>
		struct LockIsRealInternal<NullSection>
		{
			typedef std::false_type type;
		};


		//This is the owning shared reference class which has the pointer to the object
		//It also holds the reference count
		template< class R >
		class SharedRef final
		{
			friend class qor::Ref< R >;

		private:

			typedef typename std::is_abstract<R> is_abstract;

		public:

			template< typename... _p >
			SharedRef(size_t count, _p&&... p1) : m_p(nullptr), m_RefCount(0), m_Section()
			{
				//This is where the underlying raw object gets allocated iff its type is constructable
				m_p = AllocateOnlyConcreteTypesFunctor<R, is_abstract::value>::template Allocate<_p...>(count, std::forward<_p>(p1)...);
				m_p ? SetDeleter() : throw std::logic_error("Cannot make an instance of an abstract type.");
			}

			SharedRef(R* pr) : m_p(pr), m_RefCount(0), m_Section()
			{
				if(m_p != nullptr){ SetDeleter(); }
			}

            inline R* AllocateConcreteType(size_t count) const
            {
                return allocator_of<R>::type::template Allocate<R>(count);
            }

			//The same as above but for default constructed target types
			SharedRef(size_t count) : m_p(nullptr), m_RefCount(0), m_Section()
			{
                if(!is_abstract::value)
                {
    				m_p = AllocateConcreteType(count);
                }

				if (m_p != nullptr)
				{
					SetDeleter();
				}
				else
				{
					throw std::logic_error("Cannot make an instance of an abstract type.");
				}
			}

			SharedRef() : m_p(nullptr), m_RefCount(0), m_Section()
			{ }

			SharedRef(const SharedRef< R >& Src) = delete;
			SharedRef& operator = (const SharedRef< R >& Src) = delete;

			//Construct and return an outer non shared reference around this inner shared reference
			inline Ref< R > _Ref(void) const
			{
				return Ref< R >(this);
			}

			virtual ~SharedRef() noexcept(false)
			{
				if (m_p)
				{
					throw std::logic_error("An object still exists when its owning reference has been destroyed. It will leak.");
				}
			}

			bool IsNull(void) const noexcept
			{
				return m_p == nullptr;
			}

			unsigned long AddRef(void) const
			{
				return ++m_RefCount;
			}

			unsigned long Release(void) const
			{
				Lock();
				unsigned long result = --m_RefCount;//Move refcount that's about to be deleted to the stack
				result == 0 ? m_deleter() : Unlock();//deleter will unlock if called
				return result;
			}

			//Never call this unless you know the real object has gone for good.
			inline void Reset(void) const
			{
				Lock();
				m_p = nullptr;
				Unlock();
			}

			constexpr bool LockIsReal() const noexcept{ return LockIsRealInternal< typename sync_of<R>::type >::type::value; }

			inline void Lock() const{ m_Section.Acquire(); }

			inline void Unlock() const{ m_Section.Release(); }

			inline bool IsLocked() const{ return m_Section.IsLocked(); }//Not reliable, just a guide for warning about unlocked access

			template< class TDerived >
			bool Configure() const
			{
				bool result = false;
				Lock();
				if (m_RefCount == 1)
				{
					instancer_of<R>::type::template Release<R>(m_p, 1);
					m_p = nullptr;
					m_p = allocator_of<TDerived>::type::Allocate(1);
					if (m_p != nullptr)
					{
						SetDeleter();
						result = true;
					}
				}
				Unlock();
				return result;
			}

			template< class TDerived, typename... _p >
			bool Configure( _p&& ... p1) const
			{
				bool result = false;
				Lock();
				if (m_RefCount == 1)
				{
					instancer_of<R>::type::template Release<R>(m_p, 1);
					m_p = nullptr;
					m_p = allocator_of<TDerived>::type::Allocate(1, std::forward<_p>(p1)...);
					if (m_p != nullptr)
					{
						SetDeleter();
						result = true;
					}
				}
				Unlock();
				return result;
			}

		private:

			void SetDeleter() const
			{
				// Note: the original code registered a "back pointer" here:
                //   int** ppBack = ((int**)m_p) - 1; *ppBack = (int*)(this);
                // That slot belongs to the allocator header (DebugAllocator::dbgInfo in debug
                // builds, whose layout is {Count, Size, Line, File, BackRef}). A fixed offset of
                // one pointer before the object lands on the File/Line fields, not on BackRef,
                // and the write was a truncated 32-bit pointer anyway. The corrupted File slot
                // (adjacent to Count/Size) made DebugAllocator::Free read a garbage Count and
                // spin the "for(element < info->Count) t->~T();" destructor loop forever, which
                // is what hung every parser test at teardown. Nothing in the codebase ever reads
                // BackRef (it is only initialised to nullptr), so the registration is simply
                // dropped here.
				m_deleter = [this]()
				{
					internal_del_ref<R>(m_p);
					m_p = nullptr;//drop our pointer
					Unlock();
    				source_of< Ref< R > >::type::Free(reinterpret_cast<byte*>(const_cast<SharedRef< R >*>(this)), sizeof(SharedRef< R >));
				};
			}

			R* ptr(void) const
			{
				return m_p;
			}

			template<class D>
			const SharedRef<D>* As() const
			{
				if((byte*)m_p == (byte*)(dynamic_cast<D*>(m_p)))
				{
					return (const SharedRef<D>*)(this);
				}
				return (const SharedRef<D>*)(this);
			}

			void Attach(R* pt) const
			{
				Lock();
				if (m_p == nullptr)
				{
					m_p = pt;
					m_RefCount = 0;
					SetDeleter();
				}
				Unlock();
			}

			mutable R* m_p;
			mutable std::atomic< unsigned long > m_RefCount;
			mutable typename sync_of< R >::type m_Section;
			mutable std::function<void()> m_deleter;
		};

	}//detail
}//qor

#endif//QOR_PP_H_SHAREDREF
