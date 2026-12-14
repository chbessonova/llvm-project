// REQUIRES: x86-registered-target, aarch64-registered-target
//
// Compare object bytes and CAS IDs across modes on x86-64 and AArch64.
// The input covers several relocation types, BSS, and a long section name.
//
// RUN: rm -rf %t && mkdir -p %t
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple x86_64-pc-windows-msvc \
// RUN:   -filetype=obj %s -o %t/x64.obj
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-casid %s -o %t/x64.casid
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-native \
// RUN:   --mccas-emit-casid-file %s -o %t/x64.native.obj
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   --mccas-emit-casid-file %s -o %t/x64.verify.obj
// RUN: cmp %t/x64.obj %t/x64.native.obj
// RUN: cmp %t/x64.obj %t/x64.verify.obj
// RUN: cmp %t/x64.casid %t/x64.native.obj.casid
// RUN: cmp %t/x64.casid %t/x64.verify.obj.casid
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   -mc-cas-reloc-encode-in=Section --mccas-emit-casid-file \
// RUN:   %s -o %t/x64.section.obj
// RUN: cmp %t/x64.obj %t/x64.section.obj
// RUN: cmp %t/x64.casid %t/x64.section.obj.casid
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple aarch64-pc-windows-msvc \
// RUN:   -filetype=obj %s -o %t/a64.obj
// RUN: llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-casid %s -o %t/a64.casid
// RUN: llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-native \
// RUN:   --mccas-emit-casid-file %s -o %t/a64.native.obj
// RUN: llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   --mccas-emit-casid-file %s -o %t/a64.verify.obj
// RUN: cmp %t/a64.obj %t/a64.native.obj
// RUN: cmp %t/a64.obj %t/a64.verify.obj
// RUN: cmp %t/a64.casid %t/a64.native.obj.casid
// RUN: cmp %t/a64.casid %t/a64.verify.obj.casid
// RUN: llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   -mc-cas-reloc-encode-in=Section --mccas-emit-casid-file \
// RUN:   %s -o %t/a64.section.obj
// RUN: cmp %t/a64.obj %t/a64.section.obj
// RUN: cmp %t/a64.casid %t/a64.section.obj.casid
//
// lit.local.cfg selects the CAS backend in Verify mode.
//
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj \
// RUN:   -cas=%t/cas %s -o %t/env.obj
// RUN: cmp %t/x64.obj %t/env.obj

	.text
	.globl	f
f:
	.long	0
	.data
	.globl	data
data:
	.quad	f
	.quad	g
	.rva	f
	.secrel32	data
	.secidx	f
	.bss
	.zero	16
	.section	.rdata$long_section_name,"dr"
	.ascii	"the name of this section goes in the string table"
