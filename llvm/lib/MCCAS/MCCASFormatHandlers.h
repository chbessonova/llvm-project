//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// This file declares the factories that MCCASFormatHandler::create() calls.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_MCCAS_MCCASFORMATHANDLERS_H
#define LLVM_LIB_MCCAS_MCCASFORMATHANDLERS_H

#include <memory>

namespace llvm {
namespace mccasformats {
namespace v1 {

class MCCASFormatHandler;

std::unique_ptr<MCCASFormatHandler>
createMachOFormatHandler(bool IsLittleEndian);

} // namespace v1
} // namespace mccasformats
} // namespace llvm

#endif // LLVM_LIB_MCCAS_MCCASFORMATHANDLERS_H
