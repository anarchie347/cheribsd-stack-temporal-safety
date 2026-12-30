/*-
 * Copyright (c) 2025 Dapeng Gao
 *
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * This software was developed by SRI International, the University of
 * Cambridge Computer Laboratory (Department of Computer Science and
 * Technology), and Capabilities Limited under Defense Advanced Research
 * Projects Agency / Air Force Research Laboratory (DARPA/AFRL) Contract
 * No. FA8750-24-C-B047 ("DEC").
 */

#include <sys/mman.h>

#include <cheri/cherireg.h>
#include <cheriintrin.h>
#include <stdlib.h>
#include <string.h>
#include<stdio.h>


#include "libc_private.h"

/*
	with CHERI_STACK_TEMP_SAFETY, mmap should return a capability without STORE_LOCAL.
	however some TCB code needs STORE_LOCAL capabilities from mmap.
	So when CHERI_STACK_TEMP_SAFETY is enabled, there is __mmap (for regular use, strips STORE_LOCAL), and __mmap_sl (only accessible by TCB, retains STORE_LOCAL)
*/


static __used void *
#if defined(CHERI_STACK_TEMP_SAFETY) && defined(CHERI_LIB_C18N)
__mmap_sl(void *addr, size_t len, int prot, int flags, int fd, off_t offset)
#else
__mmap(void *addr, size_t len, int prot, int flags, int fd, off_t offset)
#endif
{
	void *ret;

	ret = __sys_mmap(addr, len, prot, flags, fd, offset);
#ifdef CHERI_LIB_C18N
	if (ret != MAP_FAILED && _rtld_c18n_is_enabled()) {
		uint64_t perms;

		perms = CHERI_PERM_SYSCALL;
#ifdef __aarch64__
		perms |= CHERI_PERM_EXECUTIVE;
#endif
		ret = cheri_perms_clear(ret, perms);
	}
#endif
	return (ret);
}

#if defined(CHERI_STACK_TEMP_SAFETY) && defined(CHERI_LIB_C18N)
static __used void *
__mmap(void *addr, size_t len, int prot, int flags, int fd, off_t offset)
{
	void *result = __mmap_sl(addr, len, prot, flags, fd, offset);
	//printf("hello this is my testing message\n");
	if (getenv("LD_CHERI_STACK_TEMP_SAFETY") != NULL) {
		result = __builtin_cheri_perms_and(result, ~CHERI_PERM_STORE_LOCAL_CAP);
		//result = cheri_perms_clear(result, CHERI_PERM_STORE_LOCAL_CAP);
	}
	return result;
}
#endif

__weak_reference(__mmap, mmap);
#if defined(CHERI_STACK_TEMP_SAFETY) && defined(CHERI_LIB_C18N)
__weak_reference(__mmap_sl, mmap_sl);
#endif