#ifdef CHERI_STACK_TEMP_SAFETY
#include <cheriintrin.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/mman.h>
#include "cheribsdtest.h"

#ifdef __CHERI_PURE_CAPABILITY__

CHERIBSDTEST(
    csts_localstack,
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
    csts_no_sl_heap,
    "Check that heap capabiltiies do not have STORE_LOCAL",
    .ct_flags = CT_FLAG_STDOUT_IGNORE
)
{
    void *hp_ptr = malloc(1);
    cheri_perms_t has_sl = cheri_perms_get(hp_ptr) & CHERI_PERM_STORE_LOCAL_CAP;
    CHERIBSDTEST_VERIFY2(has_sl == 0, "Heap capabilities have STORE_LOCAL");

    cheribsdtest_success();
}

CHERIBSDTEST(
    csts_no_sl_mmap_anon,
    "Check that anonymous mmap regions do not have STORE_LOCAL",
    .ct_flags = CT_FLAG_STDOUT_IGNORE
)
{
    void *mmaped = mmap(NULL, getpagesize(), PROT_READ | PROT_WRITE,
	    MAP_ANON | MAP_SHARED, -1, 0);
    cheri_perms_t has_sl = cheri_perms_get(mmaped) & CHERI_PERM_STORE_LOCAL_CAP;
    CHERIBSDTEST_VERIFY2(mmaped != MAP_FAILED, "mmap operation failed");
    CHERIBSDTEST_VERIFY2(has_sl == 0, "anonymous mmap region has STORE_LOCAL");

    cheribsdtest_success();
}

CHERIBSDTEST(
    csts_mmapsl_restricted,
    "Check that non-TCB compartments cannot call mmap_sl in libsys",
    .ct_flags = CT_FLAG_STDOUT_IGNORE
)
{
    //mmap_sl(NULL, getpagesize(), PROT_READ | PROT_WRITE, MAP_ANON  MAP_SHARED, -1, 0);

    cheribsdtest_failure_err("mmap_sl was not restricted to TCB");
}

#endif
#endif // CHERI_STACK_TEMP_SAFETY