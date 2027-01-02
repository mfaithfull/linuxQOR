// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/property/property.md

#ifndef QOR_PP_H_PROPERTY
#define QOR_PP_H_PROPERTY

#include <algorithm>
#include <cstddef>
#include <memory>
#include <string_view>
#include <type_traits>
#include <typeinfo>
#include <utility>

#include "propertyname.h"
#include "propertyvalue.h"
#include "src/platform/compiler/compiler.h"
#include "src/qor/reflection/reflection.h"

namespace qor {

	template <std::size_t I, std::size_t N>
	struct PropertyGenerator;

	//Passed as the WhatFor argument of qor::reflection::is_reflectable so a
	//specialisation can opt a type out of property conversion without affecting
	//other users of the reflection library
	struct PropertyReflectionTag {};

	//True when T is a class the reflection library can decompose into named
	//fields, so its property form is a nested Property rather than an opaque
	//std::any. Scalars, std::string and other non-aggregate class types are
	//false and stay in std::any.
	template< class T >
	inline constexpr bool qor_property_struct_v = std::is_class_v< std::remove_cv_t< T > >
		&& qor::reflection::is_implicitly_reflectable_v< std::remove_cv_t< T >, PropertyReflectionTag >;

	//A named value. PropertyBase has been flattened in: Property is a value
	//type, is not polymorphic and is copyable and movable
	class qor_pp_module_interface(QOR_PROPERTY) Property
	{
	public:

		Property(const PropertyName & name) : m_name(name) {}
		Property(const PropertyName & name, const PropertyValue & value) : m_name(name), m_value(value) {}

		void SetName(const PropertyName & name)
		{
			m_name = name;
		}

		PropertyName GetName() const
		{
			return m_name;
		}

		PropertyValue Value() const
		{
			return m_value;
		}

		void SetNull()
		{
			m_value.SetNull();
		}

		PVT GetType() const
		{
			return m_value.GetType();
		}

		bool IsNull() const { return m_value.IsNull(); }
		bool IsValue() const { return m_value.IsValue(); }
		bool IsProperty() const { return m_value.IsProperty(); }
		bool IsVector() const { return m_value.IsVector(); }
		bool IsMap() const { return m_value.IsMap(); }

		template< class T >
		bool CheckValueType() const
		{
			return m_value.CheckValueType<T>();
		}

		template< class T >
		T Get() const
		{
			return m_value.Get<T>();
		}

		const PropertyVector & GetVector() const
		{
			return m_value.GetVector();
		}

		const PropertyMap & GetMap() const
		{
			return m_value.GetMap();
		}

		Property* GetProperty()
		{
			return m_value.GetProperty();
		}

		const Property* GetProperty() const
		{
			return m_value.GetProperty();
		}

		//The single setter path: Set(x) replaces the whole value, accepting a
		//scalar, a Property, a PropertyVector, a PropertyMap or another
		//PropertyValue
		template< class T >
		void Set(T && t)
		{
			m_value.Set(std::forward<T>(t));
		}

		template< class T >
		static Property FromStruct(const T & t)
		{
			constexpr std::size_t fieldCount = qor::reflection::detail::fields_count<T>();
			Property result(PropertyName{ qor::compiler::demangle<T>() });
			PropertyVector fields;
			PropertyGenerator<0, fieldCount>::Generate(fields, qor::reflection::detail::tie_as_tuple(t), t);
			result.Set(std::move(fields));
			return result;
		}

		//Rebuilds a struct from the property tree produced by FromStruct. A
		//field whose type is a reflectable class binds recursively to a nested
		//Property, a PropertyVector of fields or a PropertyMap keyed by field
		//name; every other field binds only when the property holds a value of
		//exactly that type. Fields with no matching name, a null value or a
		//value of another type keep their value initialised default.
		template< class T >
		T ToStruct() const
		{
			return ToStructImpl<T>(*this, 0);
		}

	private:

		PropertyName m_name;
		PropertyValue m_value;

		//Bounds the walk down a hand built tree; the tree FromStruct builds is
		//already bounded by the nesting of the struct type
		static constexpr std::size_t MaxStructDepth = 64;

		template< class T >
		static T ToStructImpl(const Property & property, std::size_t depth)
		{
			//Value initialised so an unbound field is a known default rather
			//than indeterminate
			T result{};
			if (depth >= MaxStructDepth)
			{
				return result;
			}
			if (property.IsVector())
			{
				//Hoisted out of the callback: one lookup, not one per field
				FillFromFields(result, property.GetVector(), depth + 1);
			}
			else if (property.IsMap())
			{
				FillFromMap(result, property.GetMap(), depth + 1);
			}
			else if (property.IsProperty())
			{
				const Property* nested = property.GetProperty();
				if (nested != nullptr)
				{
					result = ToStructImpl<T>(*nested, depth + 1);
				}
			}
			return result;
		}

		template< class T >
		static void FillFromFields(T & result, const PropertyVector & fields, std::size_t depth)
		{
			qor::reflection::for_each_field_with_name(result, [&fields, depth](std::string_view name, auto & value, std::size_t /*i*/)
				{
					using VT = std::remove_reference_t<decltype(value)>;
					auto it = std::find_if(fields.cbegin(), fields.cend(), [name](const Property & prop)->bool
						{
							return prop.GetName() == name;
						}
					);
					if (it != fields.cend())
					{
						AssignField(*it, value, depth);
					}
				}
			);
		}

		template< class T >
		static void FillFromMap(T & result, const PropertyMap & entries, std::size_t depth)
		{
			qor::reflection::for_each_field_with_name(result, [&entries, depth](std::string_view name, auto & value, std::size_t /*i*/)
				{
					auto it = entries.find(PropertyName(name));
					if (it != entries.end())
					{
						AssignField(it->second, value, depth);
					}
				}
			);
		}

		template< class T >
		static void AssignField(const Property & field, T & value, std::size_t depth)
		{
			if constexpr (qor_property_struct_v< T >)
			{
				if (field.IsProperty() || field.IsVector() || field.IsMap())
				{
					value = ToStructImpl<T>(field, depth);
					return;
				}
			}
			if (field.CheckValueType<T>())
			{
				value = field.Get<T>();
			}
		}
	};

	//PropertyValue members that need Property to be complete

	inline void PropertyTreeDeleter::operator()(PropertyVector * p) const
	{
		delete p;
	}

	inline void PropertyTreeDeleter::operator()(PropertyMap * p) const
	{
		delete p;
	}

	inline void PropertyTreeDeleter::operator()(Property * p) const
	{
		delete p;
	}

	template< class T >
	inline bool PropertyValue::CheckValueType() const
	{
		const std::any* value = std::get_if< std::any >(&m_variant);
		return value != nullptr && value->type() == typeid(T);
	}

	template< class T >
	inline T PropertyValue::Get() const
	{
		return std::any_cast< T >(std::get< std::any >(m_variant));
	}

	inline PropertyValue::PropertyValue(const PropertyValue & src)
		: m_variant(Clone(src.m_variant))
	{
	}

	//A moved-from PropertyValue is left null rather than holding the moved-from
	//alternative of the variant, whose unique_ptr would be empty
	inline PropertyValue::PropertyValue(PropertyValue && src)
		: m_variant(std::move(src.m_variant))
	{
		src.m_variant = std::monostate();
	}

	inline PropertyValue & PropertyValue::operator =(const PropertyValue & src)
	{
		if (&src != this)
		{
			m_variant = Clone(src.m_variant);
		}
		return *this;
	}

	inline PropertyValue & PropertyValue::operator =(PropertyValue && src)
	{
		if (&src != this)
		{
			m_variant = std::move(src.m_variant);
			src.m_variant = std::monostate();
		}
		return *this;
	}

	inline PropertyValue::~PropertyValue() = default;

	inline void PropertyValue::SetNull()
	{
		m_variant = std::monostate();
	}

	template< class T >
	inline PropertyValue & PropertyValue::Set(T && t)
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

	inline const PropertyVector & PropertyValue::GetVector() const
	{
		return *std::get< std::unique_ptr< PropertyVector, PropertyTreeDeleter > >(m_variant);
	}

	inline const PropertyMap & PropertyValue::GetMap() const
	{
		return *std::get< std::unique_ptr< PropertyMap, PropertyTreeDeleter > >(m_variant);
	}

	inline Property* PropertyValue::GetProperty()
	{
		return std::get< std::unique_ptr< Property, PropertyTreeDeleter > >(m_variant).get();
	}

	inline const Property* PropertyValue::GetProperty() const
	{
		return std::get< std::unique_ptr< Property, PropertyTreeDeleter > >(m_variant).get();
	}

	inline PropertyValue::ValueVariant PropertyValue::Clone(const ValueVariant & src)
	{
		return std::visit([](const auto & held) -> ValueVariant
			{
				using HeldType = std::decay_t<decltype(held)>;
				if constexpr (std::is_same_v< HeldType, std::unique_ptr< PropertyVector, PropertyTreeDeleter > >)
				{
					return held ? HeldType(new PropertyVector(*held)) : HeldType();
				}
				else if constexpr (std::is_same_v< HeldType, std::unique_ptr< PropertyMap, PropertyTreeDeleter > >)
				{
					return held ? HeldType(new PropertyMap(*held)) : HeldType();
				}
				else if constexpr (std::is_same_v< HeldType, std::unique_ptr< Property, PropertyTreeDeleter > >)
				{
					return held ? HeldType(new Property(*held)) : HeldType();
				}
				else
				{
					return held;
				}
			}, src);
	}

}//qor

#include "propertygenerator.h"

#endif//QOR_PP_H_PROPERTY
