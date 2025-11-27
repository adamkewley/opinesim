/* -------------------------------------------------------------------------- *
 *                        OpenSim:  PropertyDblArray.h                        *
 * -------------------------------------------------------------------------- *
 * The OpenSim API is a toolkit for musculoskeletal modeling and simulation.  *
 * See http://opensim.stanford.edu and the NOTICE file for more information.  *
 * OpenSim is developed at Stanford University and supported by the US        *
 * National Institutes of Health (U54 GM072970, R24 HD065690) and by DARPA    *
 * through the Warrior Web program.                                           *
 *                                                                            *
 * Copyright (c) 2005-2017 Stanford University and the Authors                *
 * Author(s): Frank C. Anderson                                               *
 *                                                                            *
 * Licensed under the Apache License, Version 2.0 (the "License"); you may    *
 * not use this file except in compliance with the License. You may obtain a  *
 * copy of the License at http://www.apache.org/licenses/LICENSE-2.0.         *
 *                                                                            *
 * Unless required by applicable law or agreed to in writing, software        *
 * distributed under the License is distributed on an "AS IS" BASIS,          *
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.   *
 * See the License for the specific language governing permissions and        *
 * limitations under the License.                                             *
 * -------------------------------------------------------------------------- */

/* Note: This code was originally developed by Realistic Dynamics Inc.
 * Author: Frank C. Anderson
 */

#pragma once

#ifdef _WIN32
#pragma warning( disable : 4251 )
#endif

#include <OpenSim/Common/Array.h>
#include <OpenSim/Common/Property_Deprecated.h>

#include <libopinesim/opinesimconfig.h>

#include <string>

namespace OpenSim
{

/**
 * Class PropertyDblArray extends class Property.  It consists of an
 * array of doubles (i.e., Array<double>) and the methods for accessing
 * and modifying this array.
 *
 * @version 1.0
 * @author Frank C. Anderson
 */
class OPINESIM_API PropertyDblArray : public Property_Deprecated
{

//=============================================================================
// DATA
//=============================================================================
protected:
    /** Array of doubles. */
    Array<double> _array;

//=============================================================================
// METHODS
//=============================================================================
    //--------------------------------------------------------------------------
    // CONSTRUCTION
    //--------------------------------------------------------------------------
public:
    PropertyDblArray();
    PropertyDblArray(const std::string &aName,
        const Array<double> &aArray);
    PropertyDblArray(const std::string &aName,
        int aSize,const double aArray[]);
    PropertyDblArray(const PropertyDblArray &aProperty);

    bool isArrayProperty() const override {return true;}

    PropertyDblArray* clone() const override;

    int getNumValues() const override {return getArraySize();}

    //--------------------------------------------------------------------------
    // OPERATORS
    //--------------------------------------------------------------------------
public:
#ifndef SWIG
    PropertyDblArray& operator=(const PropertyDblArray &aProperty);
#endif

    void assign(const AbstractProperty& that) override;

    //--------------------------------------------------------------------------
    // GET AND SET
    //--------------------------------------------------------------------------
public:
    // TYPE
    std::string getTypeName() const override;
    // VALUE
    void setValue(const Array<double> &aArray) override;
    void setValue(int aSize,const double aArray[]) override;

    Array<double>& getValueDblArray() override;
#ifndef SWIG
    const Array<double>& getValueDblArray() const override;
#endif
    // VALUE as String
    std::string toString() const override;
    // SIZE
    int getArraySize() const override { return _array.getSize(); }
    void clearValues() override {
        _array.setSize(0);
    }

//=============================================================================
};  // END of class PropertyDblArray

}
