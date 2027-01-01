// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/memory/factory/internalfactory.md

#ifndef QOR_PP_H_INTERNALFACTORY
#define QOR_PP_H_INTERNALFACTORY

//The purpose of a factory is create and dispose of instances of a type.
#include <memory>

#include "src/qor/memory/memory.h"
#include "src/qor/memory/reference/reference.h"

namespace qor
{
    //factoryFunctor template specializations for each of the Reference types.
    //Each creates and destroys/recycles objects in terms of a of 
    //the ref_of< T >::type for that object

    template< class T, class Tref >
    struct factoryFunctor
    {
        static void Destruct(size_t /*count*/, T* t)
        {
            allocator_of<T>::type::Free(t);
        }

        static Tref Construct(size_t count)
        {
            T* t = allocator_of<T>::type::Allocate(count);
            return Tref(t, true, count);
        }

        template< typename... _p >
        static Tref Construct(size_t count, _p... p1)
        {
            T* t = allocator_of<T>::type::Allocate(count, p1...);
            return Tref(t, true, count);
        }
    };

    template< class T >
    struct factoryFunctor< T, std::unique_ptr< T, void(*)(T*) > >
    {
        static void Destruct(size_t /*count*/, T* t)
        {
            allocator_of<T>::type::Free(t);
        }

        static std::unique_ptr< T, void(*)(T*) > Construct(size_t count)
        {
            T* t = allocator_of<T>::type::template Allocate< T >(count);
            return std::unique_ptr<T, void(*)(T*)>(t, qor::internal_del_ref<T>);
        }

        template< typename... _p >
        static std::unique_ptr< T, void(*)(T*) > Construct(size_t count, _p&&... p1)
        {
            T* t = allocator_of<T>::type::template Allocate<T, _p...>(count, std::forward<_p>(p1)...);
            return std::unique_ptr<T, void(*)(T*)>(t, qor::internal_del_ref<T>);
        }

        static std::unique_ptr< T, void(*)(T*) > ConstructFromExisting(T* t)
        {
            std::unique_ptr< T > ptr(t, qor::internal_del_ref<T>);
            return ptr;
        }

    };

    template< class T >
    struct factoryFunctor< T, std::shared_ptr< T > >
    {
        static void Destruct(size_t /*count*/, T* t)
        {
            allocator_of<T>::type::Free(t);
        }

        static std::shared_ptr< T > Construct(size_t count)
        {
            T* t = allocator_of<T>::type::template Allocate< T >(count);
            return std::shared_ptr<T>(t, qor::internal_del_ref<T>);
        }

        template< typename... _p >
        static std::shared_ptr< T > Construct(size_t count, _p&&... p1)
        {
            T* t = allocator_of<T>::type::template Allocate<T, _p...>(count, std::forward<_p>(p1)...);
            return std::shared_ptr<T>(t, qor::internal_del_ref<T>);
        }

        static std::shared_ptr< T > ConstructFromExisting(T* t)
        {
            std::shared_ptr< T > ptr(t, qor::internal_del_ref<T>);
            return ptr;
        }

    };

    template< class T >
    struct factoryFunctor< T, Ref< T > >
    {
        static void Destruct(size_t /*count*/, T* t)
        {
            allocator_of<T>::type::Free(t);
        }

        static Ref< T > Construct(size_t count)
        {
            void* mem = source_of< Ref< T > >::type::Source(sizeof(detail::SharedRef< T >));
            detail::SharedRef< T >* shared = new(mem) detail::SharedRef< T >(count);
            return shared->_Ref();
        }

        template< typename... _p >
        static Ref< T > Construct(size_t count, _p&&... p1)
        {
            return (
                new(source_of< Ref< T > >::type::Source(sizeof(detail::SharedRef< T >)))
                detail::SharedRef< T >(count, std::forward<_p>(p1)...)
            )->_Ref();
        }

        static Ref< T > ConstructFromExisting(T* t)
        {
            return (
                new(source_of< Ref<T> >::type::Source(sizeof(detail::SharedRef< T >)))
                detail::SharedRef< T >(t)
            )->_Ref();
        }
    };

    template< class T >
    struct factoryFunctor< T, FlyerRef< T > >
    {
        static void Destruct(size_t /*count*/, T* t)
        {
            CurrentThread::GetCurrent().Context().GetFlyerMap().Unconfigure(
                guid_of<T>::guid(), TypedAny<T>(t->m_pPrevious)
            );
        }

        static FlyerRef< T > Construct(size_t)
        {
            AnyObject context = CurrentThread::GetCurrent().Context().GetFlyerMap().Lookup(guid_of<T>::guid());            
            if (!context.IsNull())
            {
                FlyerRef< T > pCurrent(context.operator T*());
                return pCurrent;
            }
            return FlyerRef< T >();
        }
    };

    //Uses the appropriate factoryFunctor specialization
    //To create and destroy instances of T
    template< class T >
    class InternalFactory final
    {
    private:

        InternalFactory() = delete;
		~InternalFactory() = delete;

    public:

        static void Destruct(T* t, size_t count = 1)
        {
            factoryFunctor< T, typename ref_of<T>::type >::Destruct(count, t);
        }
        
        static ref_of<T>::type Construct(size_t count = 1)
        {
            return factoryFunctor< T, typename ref_of<T>::type >::Construct(count);
        }

        template< typename... _p >
        static ref_of<T>::type Construct(size_t count, _p... p1)
        {
			return factoryFunctor< T, typename ref_of<T>::type >::template Construct<_p...>(count, std::forward<_p>(p1)...);
        }

        static ref_of<T>::type ConstructFromExisting(T* t)
        {
            return factoryFunctor< T, typename ref_of<T>::type >::ConstructFromExisting(t);
        }
    };
}//qor

#endif//QOR_PP_H_INTERNALFACTORY
