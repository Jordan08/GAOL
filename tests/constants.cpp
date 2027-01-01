/*-*-C++-*------------------------------------------------------------------
 * GAOL -- not Just Another Interval Library
 *--------------------------------------------------------------------------
 * Copyright (c) 2001 Swiss Federal Institute of Technology, Switzerland
 * Copyright (c) 2002-2006 Laboratoire d'Informatique de
 *                         Nantes-Atlantique, France
 * Copyright (c) 2026 ENSTA, France
 *
 * By: Frederic Goualard, Jordan NININ
 *--------------------------------------------------------------------------
 * GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
 * COPYING.LIB file for information.
 *--------------------------------------------------------------------------*/

// GAOL 4's unit test check/constants.cpp, run with the checks of unit_tests.h
// rather than CppUnit (GAOL v5)
#include "unit_tests.h"

using namespace gaol;

class constants_test {
public:
  void setUp() {
  }
  void tearDown() {
  }

  // --> Beginning of tests

  // Tests of logical predicates ===================================================================
  void test_interval_const() {
    TEST_HULL(interval::two_pi(),0x1.921fb54442d18p+2,0x1.921fb54442d19p+2);
    TEST_HULL(interval::pi(),0x1.921fb54442d18p+1,0x1.921fb54442d19p+1);
    TEST_HULL(interval::half_pi(),0x1.921fb54442d18p+0,0x1.921fb54442d19p+0);
    TEST_SEQ(interval::positive(),interval(0,GAOL_INFINITY));
    TEST_SEQ(interval::negative(),interval(-GAOL_INFINITY,0));
    TEST_SEQ(interval::minus_one_plus_one(),interval(-1.0,1.0));
    TEST_SEQ(interval::one_plus_infinity(),interval(1.0,GAOL_INFINITY));
    TEST_SEQ(interval::universe(),interval(-GAOL_INFINITY,+GAOL_INFINITY));
    TEST_SEQ(interval::zero(),interval(0.0,0.0));
    TEST_SEQ(interval::one(),interval(1.0,1.0));
    TEST_EMPTY(interval::emptyset());
  }

  void test_floating_point_const() {
      // The bounds of the constant intervals, which GAOL 4 declared as doubles
      // too, for the code using it (two_pi, ln2_dn...), and GAOL v5 no longer
      // does, pi_dn, pi_up, half_pi_dn and half_pi_up apart
      CPPUNIT_ASSERT(pi_dn == interval::pi().left() && pi_up == interval::pi().right());
      CPPUNIT_ASSERT(half_pi_dn == interval::half_pi().left() && half_pi_up == interval::half_pi().right());
      TEST_SEQ(interval::pi(),interval(0x1.921fb54442d18p+1,0x1.921fb54442d19p+1));
      TEST_SEQ(interval::half_pi(),interval(0x1.921fb54442d18p+0,0x1.921fb54442d19p+0));
      TEST_SEQ(interval::two_pi(),interval(0x1.921fb54442d18p+2,0x1.921fb54442d19p+2));
      TEST_HULL(log(interval(2)),0x1.62e42fefa39efp-1,0x1.62e42fefa39f0p-1);
      TEST_SEQ(pow(interval(2),52),interval(0x1p+52));
      TEST_SEQ(pow(interval(2),51),interval(0x1p+51));
      CPPUNIT_ASSERT(std::isnan(GAOL_NAN));
      CPPUNIT_ASSERT(std::isinf(GAOL_INFINITY));
      CPPUNIT_ASSERT(GAOL_INFINITY > 0);
  }
  // <-- End of tests
};


GAOL_UNIT_MAIN(constants_test, "constants",
               GAOL_UNIT_TEST(test_interval_const),
               GAOL_UNIT_TEST(test_floating_point_const))
