// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/property/propertyvalue.md

#ifndef QOR_PP_H_PROPERTY_PROPERTYVALUE
#define QOR_PP_H_PROPERTY_PROPERTYVALUE

#include <any>
#include <cstddef>
#include <memory>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>

#include "propertyname.h"

namespace qor {

	class Property;

	//Single home for the container typedefs
	typedef std::unordered_map< PropertyName, Property > PropertyMap;
	typedef std::vector< Property > PropertyVector;

	enum class qor_pp_module_interface(QOR_PROPERTY) PVT
	{
		Value = 0,
		Property,
		Vector,
		Map,
		Null
	};

	//Destroys the recursive alternatives of PropertyValue::ValueVariant.
	//Defined in property.h, after Property is complete: the variant only ever
	//needs these declarations, so the bodies can wait for the complete type.
	struct qor_pp_module_interface(QOR_PROPERTY) PropertyTreeDeleter
	{
		void operator()(PropertyVector * p) const;
		void operator()(PropertyMap * p) const;
		void operator()(Property * p) const;
	};

	//A property value is one of: nothing, a scalar held in std::any, a
	//PropertyVector, a PropertyMap or a nested Property.
	//
	//The Property and the containers are held through std::unique_ptr because
	//a std::variant cannot have an alternative of its own (incomplete) type:
	//Property contains a PropertyValue, so a by-value alternative would make
	//the type infinitely sized. Because Property is still incomplete here, the
	//unique_ptrs use PropertyTreeDeleter, whose bodies - like the copy and move
	//operations and the container accessors below - are defined in property.h
	//where Property is complete. The copy operations deep-copy the sub-tree.
	class qor_pp_module_interface(QOR_PROPERTY) PropertyValue
	{
	public:

		using ValueVariant = std::variant<
			std::monostate,
			std::any,
			std::unique_ptr< PropertyVector, PropertyTreeDeleter >,
			std::unique_ptr< PropertyMap, PropertyTreeDeleter >,
			std::unique_ptr< Property, PropertyTreeDeleter >
		>;

		static constexpr std::size_t NullIndex = 0;
		static constexpr std::size_t ValueIndex = 1;
		static constexpr std::size_t VectorIndex = 2;
		static constexpr std::size_t MapIndex = 3;
		static constexpr std::size_t PropertyIndex = 4;

		PropertyValue() = default;

		//Defined inline in property.h, after Property is complete
		PropertyValue(const PropertyValue & src);
		PropertyValue(PropertyValue && src);
		PropertyValue & operator =(const PropertyValue & src);
		PropertyValue & operator =(PropertyValue && src);
		~PropertyValue();

		PVT GetType() const
		{
			switch (m_variant.index())
			{
			case ValueIndex:
				return PVT::Value;
			case PropertyIndex:
				return PVT::Property;
			case VectorIndex:
				return PVT::Vector;
			case MapIndex:
				return PVT::Map;
			default:
				return PVT::Null;
			}
		}

		bool IsNull() const { return m_variant.index() == NullIndex; }
		bool IsValue() const { return m_variant.index() == ValueIndex; }
		bool IsProperty() const { return m_variant.index() == PropertyIndex; }
		bool IsVector() const { return m_variant.index() == VectorIndex; }
		bool IsMap() const { return m_variant.index() == MapIndex; }

		//Defined inline in property.h, after Property is complete: they touch
		//the variant in ways that are not dependent on a template parameter,
		//so they would otherwise be resolved while Property is still
		//incomplete. CheckValueType<T> is false when this holds no value or a
		//value of another type; Get<T> throws std::bad_variant_access when
		//this holds no value and std::bad_any_cast when the held value is not
		//a T.
		template< class T >
		bool CheckValueType() const;

		template< class T >
		T Get() const;

		//Defined inline in property.h, after Property is complete.
		//GetVector/GetMap return the held container by reference and throw
		//std::bad_variant_access when this holds no vector/map; GetProperty
		//returns the nested Property or nullptr.
		const PropertyVector & GetVector() const;
		const PropertyMap & GetMap() const;
		Property* GetProperty();
		const Property* GetProperty() const;

		void SetNull()
		{
			m_variant = std::monostate();
		}

		template< class T >
		PropertyValue & Set(T && t)
		{
			using U = std::decay_t<T>;
			if constexpr (std::is_same_v< U, PropertyValue >)
			{
				*this = std::forward<T>(t);
			}
			else if constexpr (std::is_same_v< U, Property >)
			{
				m_variant = std::unique_ptr< Property, PropertyTreeDeleter >(new Property(std::forward<T>(t)));
			}
			else if constexpr (std::is_same_v< U, PropertyVector >)
			{
				m_variant = std::unique_ptr< PropertyVector, PropertyTreeDeleter >(new PropertyVector(std::forward<T>(t)));
			}
			else if constexpr (std::is_same_v< U, PropertyMap >)
			{
				m_variant = std::unique_ptr< PropertyMap, PropertyTreeDeleter >(new PropertyMap(std::forward<T>(t)));
			}
			else if constexpr (std::is_same_v< U, std::any >)
			{
				m_variant = std::forward<T>(t);
			}
			else
			{
				m_variant = std::any(std::forward<T>(t));
			}
			return *this;
		}

	private:

		//Deep copy of the variant, defined in property.h
		static ValueVariant Clone(const ValueVariant & src);

		ValueVariant m_variant;
	};

}//qor

#endif//QOR_PP_H_PROPERTY_PROPERTYVALUE
