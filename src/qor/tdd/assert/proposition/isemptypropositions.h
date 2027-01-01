// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/tdd/assert/proposition/isemptypropositions.md

//Derived from assertcc
//Copyright 2021 Sean Nash
//under BSD 3 clause license


#ifndef QOR_PP_H_SRC_QOR_TDD_ASSERT_PROPOSITION_ISEMPTYPROPOSITIONS
#define QOR_PP_H_SRC_QOR_TDD_ASSERT_PROPOSITION_ISEMPTYPROPOSITIONS

#include <memory.h>
#include "../subject/base.h"
#include "../util/failmessage.h"

namespace qor{ namespace assert{ namespace proposition{

    template <typename T, typename U>
    class IsEmptyPropositions : public virtual qor::assert::subject::Base 
    {
        protected:
        virtual const U* getValue() const = 0;

        public:
        T& isEmpty() 
        {
            if (!getValue()->empty()) 
            {
                util::FailMessage::create()
                .file(getFile())
                .line(getLine())
                .fact("map to be empty")
                .fact("Got", *getValue());
            }
            return *dynamic_cast<T*>(this);
        }

        T& isNotEmpty() 
        {
            if (getValue()->empty()) 
            {
                util::FailMessage::create()
                .file(getFile())
                .line(getLine())
                .fact("map to not be empty")
                .fact("Got", *getValue());
            }
            return *dynamic_cast<T*>(this);
        }
    };

}}}//qor::assert::proposition

#endif//QOR_PP_H_SRC_QOR_TDD_ASSERT_PROPOSITION_ISEMPTYPROPOSITIONS
