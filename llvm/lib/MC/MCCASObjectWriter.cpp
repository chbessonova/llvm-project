//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// This file implements the out-of-line parts of MCCASObjectWriter.
///
//===----------------------------------------------------------------------===//

#include "llvm/MC/MCCASObjectWriter.h"

using namespace llvm;

// Out of line, to pin the vtable to this file.
MCCASObjectWriter::~MCCASObjectWriter() = default;
