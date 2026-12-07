//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// This file implements the MachO format handler of MCCAS.
///
//===----------------------------------------------------------------------===//

#include "MCCASFormatHandlers.h"
#include "llvm/MCCAS/MCCASObjectV1.h"

using namespace llvm;
using namespace llvm::mccasformats::v1;

namespace {
/// The words of a relocation are r_word0 and r_word1 of
/// MachO::any_relocation_info.
class MachOFormatHandler final : public MCCASFormatHandler {
public:
  explicit MachOFormatHandler(bool IsLittleEndian)
      : IsLittleEndian(IsLittleEndian) {}

  unsigned getNumRelocationWords() const override { return 2; }

  uint32_t getRelocationOffset(const MCCASRelocation &R) const override {
    return R.Words[0];
  }

  unsigned getRelocationSize(const MCCASRelocation &R) const override {
    // 1 << r_length; where r_length is in r_word1 depends on the endianness.
    if (IsLittleEndian)
      return 1 << ((R.Words[1] >> 25) & 3);
    return 1 << ((R.Words[1] >> 5) & 3);
  }

private:
  bool IsLittleEndian;
};
} // namespace

std::unique_ptr<MCCASFormatHandler>
mccasformats::v1::createMachOFormatHandler(bool IsLittleEndian) {
  return std::make_unique<MachOFormatHandler>(IsLittleEndian);
}
