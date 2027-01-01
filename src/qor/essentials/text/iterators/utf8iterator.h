// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/iterators/utf8iterator.md

#ifndef QOR_PP_H_TEXT_UTF8ITERATOR
#define QOR_PP_H_TEXT_UTF8ITERATOR

#include "src/qor/essentials/iterators/iterators.h"
#include "src/qor/essentials/text/codec/codepages/utf8table.h"

namespace qor
{
    struct AdvanceUTF8ly
    {
        template<typename iteratorT>
        static void advance(iteratorT& iter, const ptrdiff_t& howManyStepsToAdvanceIter, const iteratorT& beginIter, const iteratorT& endIter, const ptrdiff_t& distanceFromBeginToIter, const ptrdiff_t& distanceFromIterToEnd)
        {
            if(howManyStepsToAdvanceIter > 0)
            {
                if(howManyStepsToAdvanceIter > distanceFromIterToEnd)
                {
                    iter = endIter;
                }
                else
                {
                    ptrdiff_t remainingSteps = howManyStepsToAdvanceIter;
                    ptrdiff_t remainingUnits = distanceFromIterToEnd;
                    while(remainingSteps > 0 && remainingUnits > 0)
                    {
                        typename iteratorT::value_type value = *iter;
                        if(value <= 0x7F)
                        {
                            --remainingSteps;
                            std::advance(iter,1);
                            --remainingUnits;
                        }
                        else
                        {
                            uint8_t decoded_length = codepoint_decoded_length[value];
                            if(decoded_length == 0 || decoded_length > 6)
                            {
                                std::advance(iter,1);
                                --remainingUnits;
                            }
                            else
                            {
                                if(decoded_length > remainingUnits)
                                {
                                    iter = endIter;
                                    break;
                                }
                                --remainingSteps;
                                std::advance(iter,decoded_length);
                                remainingUnits -= decoded_length;
                            }
                        }
                    }
                    if(remainingUnits <= 0)
                    {
                        iter = endIter;
                    }
                }
            }
            else if(howManyStepsToAdvanceIter < 0)
            {
                if((-howManyStepsToAdvanceIter) > distanceFromBeginToIter)
                {
                    iter = beginIter;
                }
                else
                {
                    ptrdiff_t remainingSteps = -howManyStepsToAdvanceIter;
                    ptrdiff_t unitsFromBegin = distanceFromBeginToIter;
                    while(remainingSteps > 0 && unitsFromBegin > 0)
                    {
                        typename iteratorT::value_type value = *iter--;
                        --unitsFromBegin;
                        if(value < 0x80 || value > 0xBF)
                        {
                            --remainingSteps;
                        }
                    }
                }
            }
        }

        template<typename iteratorT>
        static ptrdiff_t distance(const ptrdiff_t& distanceFromBeginToIter1, const ptrdiff_t& distanceFromBeginToIter2, const ptrdiff_t& /*distanceFromIterToEnd1*/, const ptrdiff_t& /*distanceFromIterToEnd2*/)
        {
            //Pointer distances will always be >= character distances 
            //and they will always reach zero at the same time 
            //so there is no need to change anything here. Any ineffciency
            //will be less than the cost of counting characters
            return (distanceFromBeginToIter2 - distanceFromBeginToIter1);
        }
    };

    template<typename containerT>
    class UTF8Iterator : public Iterator<containerT,AdvanceUTF8ly,BeginEnd>{using Iterator<containerT,AdvanceUTF8ly,BeginEnd>::Iterator;};

    template<typename containerT>
    class UTF8ConstIterator : public Iterator<containerT,AdvanceUTF8ly,cBeginEnd>{using Iterator<containerT,AdvanceUTF8ly,cBeginEnd>::Iterator;};

    template<typename containerT>
    class UTF8ReverseIterator : public Iterator<containerT,AdvanceUTF8ly,rBeginEnd>{using Iterator<containerT,AdvanceUTF8ly,rBeginEnd>::Iterator;};

    template<typename containerT>
    class UTF8ConstReverseIterator : public Iterator<containerT,AdvanceUTF8ly,crBeginEnd>{using Iterator<containerT,AdvanceUTF8ly,crBeginEnd>::Iterator;};

}//qor

#endif//QOR_PP_H_TEXT_UTF8ITERATOR