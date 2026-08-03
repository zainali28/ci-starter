#include "../src/checksum.h"
#include <stdio.h>
#include <string.h>

/* Dead-simple test runner. No framework, just asserts + a counter.
 * Real projects use Unity/Ztest, but this keeps the concept visible:
 * a test is just code that returns non-zero when something is wrong. */

static int failures = 0;

static void check(const char *name, int condition)
{
    if (condition) {
        printf("  PASS: %s\n", name);
    } else {
        printf("  FAIL: %s\n", name);
        failures++;
    }
}

int main(void)
{
    printf("Running checksum tests...\n");

    /* Known-answer test: CRC-8 of "123456789" is 0xF4 */
    const uint8_t sample[] = "123456789";
    check("crc8 known vector", crc8(sample, 9) == 0xF4);

    /* Empty input should give the seed value */
    check("crc8 empty input", crc8((const uint8_t *)"", 0) == 0x00);

    /* Same data twice must give the same result (determinism) */
    const uint8_t d[] = {0xDE, 0xAD, 0xBE, 0xEF};
    check("crc8 deterministic", crc8(d, 4) == crc8(d, 4));

    if (failures == 0) {
        printf("All tests passed.\n");
        return 0;   /* exit code 0 = success, this is what CI checks */
    } else {
        printf("%d test(s) failed.\n", failures);
        return 1;   /* non-zero = failure, CI turns red */
    }
}
