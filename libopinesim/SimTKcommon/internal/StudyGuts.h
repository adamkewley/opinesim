#pragma once

#include <SimTKcommon/internal/State.h>

namespace SimTK {

// TODO: more to come.

/**
 * This is the declaration for the Study::Guts class, the abstract object to
 * which a Study handle points. This is in a separate header file from Study
 * because only people who are extending the Study class to make their own
 * Studies need to be aware of the details. End users access only methods from
 * the Study class and classes derived from Study, never anything from
 * Study::Guts or its derived classes.
 *
 * Below is the physical layout of memory for a Study, and which
 * portions are allocated by the client program and which by the
 * binary library code. For binary compatibility, only the side
 * which allocated a piece of memory can access it. Exception: both
 * the client and library side must agree on the virtual function
 * table (VFT) ordering of the client's virtual functions.
 * @verbatim
 *               CLIENT SIDE                    .  LIBRARY SIDE
 *                                              .
 *        Study               Study::Guts       . Study::Guts::GutsRep
 *   ---------------       ------------------   .   -------------
 *  | Study::Guts*  | --> | Study::GutsRep*  | --> |   GutsRep   |
 *   ---------------       ------------------   .  |             |
 *          ^             | Concrete Guts    |  .  | Other opaque|
 *          |             | class data and   |  .  |   stuff     |
 *   ===============      | client-side VFT  |  .  |             |
 *   Concrete Study        ------------------   .  |             |
 *    adds no data                              .   -------------
 *       members
 * @endverbatim
 *
 * If the concrete Study::Guts class also has an opaque implementation,
 * as it will for concrete Studies provided by the SimTK Core, then
 * the Study author should expose only the data-free handle class
 * derived from Study.
 */
class OPINESIM_API Study::Guts {
    class GutsRep;
    friend class GutsRep;

    // This is the only data member in this class.
    GutsRep* rep; // opaque implementation of Study::Guts base class.
public:
    // Note that this serves as a default constructor since both arguments have defaults.
    explicit Guts(const String& name="<UNNAMED STUDY>",
                  const String& version="0.0.0");
    virtual ~Guts();

    const String& getName()    const;
    const String& getVersion() const;

    // Obtain the owner handle for this Study::Guts object.
    const Study& getStudy() const;
    Study& updStudy();

    void setOwnerHandle(Study&);
    bool hasOwnerHandle() const;

    explicit Guts(class GutsRep* r) : rep(r) { }
    bool           hasRep() const {return rep!=0;}
    const GutsRep& getRep() const {assert(rep); return *rep;}
    GutsRep&       updRep() const {assert(rep); return *rep;}

    // Wrap the cloneImpl virtual method.
    Study::Guts* clone() const;

protected:
    Guts(const Guts&);  // copies the base class; for use from derived class copy constructors

    // The destructor is already virtual; see above.

    virtual Study::Guts* cloneImpl() const = 0;

private:
    Guts& operator=(const Guts&); // suppress default copy assignment operator
};

}
