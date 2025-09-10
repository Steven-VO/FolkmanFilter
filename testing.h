
#ifndef FOLKMAN_TESTING_H
#define FOLKMAN_TESTING_H

#ifndef TEST_MODE
    #define TEST_MODE false
#endif

#if TEST_MODE == false
    #define NDEBUG
#endif

#include <cassert>

#define assertm(exp, msg) assert(((void)(msg), exp))
constexpr bool test_mode = TEST_MODE;

#endif //FOLKMAN_TESTING_H
