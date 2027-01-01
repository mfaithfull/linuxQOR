// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/tdd/assert/subject/priorityqueuesubject.md

//Derived from assertcc
//Copyright 2021 Sean Nash
//under BSD 3 clause license

#ifndef QOR_PP_H_SRC_QOR_TDD_ASSERT_SUBJECT_PRIORITYQUEUESUBJECT
#define QOR_PP_H_SRC_QOR_TDD_ASSERT_SUBJECT_PRIORITYQUEUESUBJECT

#include <stack>

#include "../proposition/hassizepropositions.h"
#include "../proposition/isemptypropositions.h"
#include "base.h"

namespace qor{ namespace assert{ namespace subject{

    template <typename T>
    class PriorityQueueSubject : public virtual Base,
                                public proposition::HasSizePropositions<PriorityQueueSubject<T>, T>,
                                public proposition::IsEmptyPropositions<PriorityQueueSubject<T>, T> 
    {
        const T d_value;

    protected:
        const T* getValue() const override { return &d_value; }

    public:
        PriorityQueueSubject(const bool failOnError, const char* file, int line, const T& v)
        : Base(failOnError, file, line), d_value(v) { }
    };

}}}//qor::assert::subject

#endif//QOR_PP_H_SRC_QOR_TDD_ASSERT_SUBJECT_PRIORITYQUEUESUBJECT
