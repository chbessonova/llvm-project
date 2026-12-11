//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// This file implements the COFF format handler of MCCAS.
///
//===----------------------------------------------------------------------===//

#include "MCCASFormatHandlers.h"

using namespace llvm;
using namespace llvm::mccasformats::v1;

namespace {
/// The relocation words are VirtualAddress, SymbolTableIndex and Type of
/// COFF::relocation.
class COFFFormatHandler final : public MCCASFormatHandler {
public:
  unsigned getNumRelocationWords() const override { return 3; }

  uint32_t getRelocationOffset(const MCCASRelocation &R) const override {
    return R.Words[0];
  }

  std::optional<unsigned>
  getRelocationSize(const MCCASRelocation &) const override {
    return std::nullopt;
  }

  Error materialize(const MCAssemblerRef &, MCCASReader &) const override {
    return createStringError(inconvertibleErrorCode(),
                             "MCCAS does not support writing COFF objects yet");
  }
};
} // namespace

std::unique_ptr<MCCASFormatHandler>
mccasformats::v1::createCOFFFormatHandler() {
  return std::make_unique<COFFFormatHandler>();
}
