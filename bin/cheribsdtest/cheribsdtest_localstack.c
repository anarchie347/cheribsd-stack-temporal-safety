#include <cheriintrin.h>
#include <stdlib.h>
#include <stdio.h>
#include "cheribsdtest.h"

#ifdef __CHERI_PURE_CAPABILITY__

CHERIBSDTEST(
    localstack,
    "Check that stack capabilities are Local",
    .ct_flags = CT_FLAG_STDOUT_IGNORE
)
{
    int x = 42;
    int *xptr = &x;
    cheri_perms_t has_glob = cheri_perms_get(xptr) & CHERI_PERM_GLOBAL;
    CHERIBSDTEST_VERIFY2(has_glob == 0, "Stack capabilities are not LOCAL");

    cheribsdtest_success();
}

CHERIBSDTEST(
    no_sl_heap,
    "Check that heap capabiltiies do not have STORE_LOCAL",
    .ct_flags = CT_FLAG_STDOUT_IGNORE
)
{
    void *hp_ptr = malloc(1);
    cheri_perms_t has_sl = cheri_perms_get(hp_ptr) & CHERI_PERM_STORE_LOCAL_CAP;
    CHERIBSDTEST_VERIFY2(has_sl == 0, "Heap capabilities have STORE_LOCAL");

    cheribsdtest_success();
}
#endif