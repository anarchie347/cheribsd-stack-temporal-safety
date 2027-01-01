#if defined(__CHERI_PURE_CAPABILITY__) && defined(CHERI_STACK_TEMP_SAFETY)
#include <cheriintrin.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/mman.h>
#include "cheribsdtest.h"
#include <sys/wait.h>
#include <unistd.h>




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
    .ct_flags = CT_FLAG_STDOUT_IGNORE,
)
{
    // calling mmap_sl from outside the TCB causes rtld to cause a process exit with status 1
    // cheribsdtest has no builtin way to 'pass if the child calls exit()'
    //the child exit-ing will be a test fail, therefore use fork
    const int EXPECTED_EXIT_STATUS = 1;
    int pg_size = getpagesize();
    pid_t cpid = fork();
    if (cpid < 0) {
        cheribsdtest_failure_err("Error calling fork when runnign test");
    }
    else if (cpid == 0) {
        // child
        mmap_sl(NULL, pg_size, PROT_READ | PROT_WRITE, MAP_ANON | MAP_SHARED, -1, 0);
        
    } else {
        int status = -1;
        int wait_result = waitpid(cpid, &status, 0);
        if (wait_result == -1) {
            cheribsdtest_failure_err("Error waiting on child process when running test");
        }
        int exit_status = WEXITSTATUS(status);
        CHERIBSDTEST_VERIFY2(exit_status == EXPECTED_EXIT_STATUS, "mmap_sl was callable from outside the TCB");
        cheribsdtest_success();
    }
}

#endif