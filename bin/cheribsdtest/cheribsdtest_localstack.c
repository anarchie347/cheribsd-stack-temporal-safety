#include <cheriintrin.h>
#include <stdlib.h>
#include "cheribsdtest.h"



CHERIBSDTEST(
    localstack,
    "Check that stack capabilities are Local"
)
{
    void *hp_ptr = malloc(1);
    cheri_perms_t has_sl = cheri_perms_get(hp_ptr) & CHERI_PERM_STORE_LOCAL_CAP;
    CHERIBSDTEST_VERIFY2(has_sl == 0, "Heap capabilities have STORE_LOCAL");


}

CHERIBSDTEST(
    no_sl_heap,
    "Check that heap capabiltiies do not have STORE_LOCAL"
)
{
    void *hp_ptr = malloc(1);
    cheri_perms_t has_sl = cheri_perms_get(hp_ptr) & CHERI_PERM_STORE_LOCAL_CAP
    CHERIBSDTEST_VERIFY2(has_sl == 0, "Heap capabilities have STORE_LOCAL");
}