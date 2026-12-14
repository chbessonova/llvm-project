// REQUIRES: aarch64-registered-target
//
// Exercise the ARM64 COFF writer's offset symbols at 1 MiB and 2 MiB in
// .rdata and its section-relative symbols at .Lfar and .Lfar+4 in .data.
// The relocation table also contains offsets past 1 MiB.
//
// RUN: rm -rf %t && mkdir -p %t
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple aarch64-pc-windows-msvc \
// RUN:   -filetype=obj %s -o %t/a.obj
// RUN: llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-native \
// RUN:   --mccas-emit-casid-file %s -o %t/a.native.obj
// RUN: llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   --mccas-emit-casid-file %s -o %t/a.verify.obj
// RUN: llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-casid %s -o %t/a.casid
// RUN: cmp %t/a.obj %t/a.native.obj
// RUN: cmp %t/a.obj %t/a.verify.obj
// RUN: cmp %t/a.casid %t/a.native.obj.casid
// RUN: cmp %t/a.casid %t/a.verify.obj.casid
// RUN: llvm-readobj -r --syms %t/a.verify.obj | FileCheck %s
//
// CHECK:      Section (1) .text {
// CHECK-NEXT:   0x0 IMAGE_REL_ARM64_PAGEBASE_REL21 $L.rdata_1
// CHECK-NEXT:   0x4 IMAGE_REL_ARM64_PAGEOFFSET_12A $L.rdata_1
// CHECK-NEXT:   0x8 IMAGE_REL_ARM64_PAGEBASE_REL21 $L.rdata_2
// CHECK-NEXT:   0xC IMAGE_REL_ARM64_PAGEOFFSET_12L $L.rdata_2
// CHECK-NEXT:   0x10 IMAGE_REL_ARM64_SECREL_HIGH12A .Lfar
// CHECK-NEXT:   0x14 IMAGE_REL_ARM64_SECREL_LOW12A .Lfar
// CHECK-NEXT:   0x18 IMAGE_REL_ARM64_SECREL_LOW12L $L.data_secrel_1
// CHECK-NEXT: }
// CHECK-NEXT: Section (4) .rdata {
// CHECK-NEXT:   0x0 IMAGE_REL_ARM64_ADDR64 f
// CHECK-NEXT:   0x100008 IMAGE_REL_ARM64_ADDR64 f
// CHECK-NEXT:   0x1FFFF8 IMAGE_REL_ARM64_ADDR64 $L.rdata_1
// CHECK-NEXT:   0x200000 IMAGE_REL_ARM64_ADDR64 f
// CHECK-NEXT: }
//
// CHECK:      Name: $L.rdata_1
// CHECK-NEXT: Value: 1048576
// CHECK-NEXT: Section: .rdata (4)
// CHECK:      StorageClass: Label
// CHECK:      Name: $L.rdata_2
// CHECK-NEXT: Value: 2097152
// CHECK-NEXT: Section: .rdata (4)
// CHECK:      StorageClass: Label
// CHECK:      Name: .Lfar
// CHECK-NEXT: Value: 4096
// CHECK-NEXT: Section: .data (2)
// CHECK:      StorageClass: Label
// CHECK:      Name: $L.data_secrel_1
// CHECK-NEXT: Value: 4100
// CHECK-NEXT: Section: .data (2)
// CHECK:      StorageClass: Label

	.text
f:
	adrp	x0, .Lmid
	add	x0, x0, :lo12:.Lmid
	adrp	x1, .Lend+8
	ldr	x1, [x1, :lo12:.Lend+8]
	add	x2, x2, :secrel_hi12:.Lfar
	add	x2, x2, :secrel_lo12:.Lfar
	ldr	w3, [x3, :secrel_lo12:.Lfar+4]
	ret

	.section	.rdata,"dr"
	.xword	f
	.fill	1048576
.Lmid:					// 1 MiB + 8
	.xword	f
	.fill	1048576 - 16 - 8
.Lend:					// 2 MiB - 8
	.xword	.Lmid
	.xword	f

	.data
	.fill	4096
.Lfar:					// 4 KiB
	.long	1, 2
