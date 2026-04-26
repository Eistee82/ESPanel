#include <unity.h>

void setUp(void)    {}
void tearDown(void) {}

extern void run_element_tests();
extern void run_helper_tests();

int main(int, char**) {
    UNITY_BEGIN();
    run_element_tests();
    run_helper_tests();
    return UNITY_END();
}
