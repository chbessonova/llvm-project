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
#include "llvm/Support/EndianStream.h"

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

  RelEncodeLoc getDefaultRelocationLocation() const override {
    return RelEncodeLoc::Section;
  }

  bool isSupportedRelocationLocation(RelEncodeLoc Location) const override {
    return Location == RelEncodeLoc::Section;
  }

  Error materialize(const MCAssemblerRef &Asm,
                    MCCASReader &Reader) const override;
  Error onSectionRelocations(raw_ostream &OS,
                             SectionRelocationLists Lists) const override;
};
} // namespace

Error COFFFormatHandler::materialize(const MCAssemblerRef &Asm,
                                     MCCASReader &Reader) const {
  if (auto HeaderSize = materializeData<HeaderRef>(Reader.OS, Asm); !HeaderSize)
    return HeaderSize.takeError();

  auto Sections = findSectionFromAsm<GroupRef>(Asm);
  if (!Sections)
    return Sections.takeError();
  if (auto SectionsSize = Sections->materialize(Reader); !SectionsSize)
    return SectionsSize.takeError();

  if (auto SymbolsSize = materializeData<LinkEditRef>(Reader.OS, Asm);
      !SymbolsSize)
    return SymbolsSize.takeError();

  auto Strings = findSectionFromAsm<SymbolTableRef>(Asm);
  if (!Strings)
    return Strings.takeError();
  if (auto StringsSize = Strings->materialize(Reader); !StringsSize)
    return StringsSize.takeError();

  return Error::success();
}

static void writeCOFFRelocation(raw_ostream &OS, uint32_t VirtualAddress,
                                uint32_t SymbolTableIndex, uint16_t Type) {
  support::endian::write<uint32_t>(OS, VirtualAddress, endianness::little);
  support::endian::write<uint32_t>(OS, SymbolTableIndex, endianness::little);
  support::endian::write<uint16_t>(OS, Type, endianness::little);
}

Error COFFFormatHandler::onSectionRelocations(
    raw_ostream &OS, SectionRelocationLists Lists) const {
  for (const auto &Relocs : Lists) {
    // The overflow record counts the relocations, including itself.
    if (Relocs.size() >= 0xffff)
      writeCOFFRelocation(OS, Relocs.size() + 1, 0, 0);
    for (const MCCASRelocation &R : Relocs)
      writeCOFFRelocation(OS, R.Words[0], R.Words[1], R.Words[2]);
  }
  return Error::success();
}

std::unique_ptr<MCCASFormatHandler>
mccasformats::v1::createCOFFFormatHandler() {
  return std::make_unique<COFFFormatHandler>();
}
