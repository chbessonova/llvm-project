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
#include "llvm/Support/EndianStream.h"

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

  std::optional<unsigned>
  getRelocationSize(const MCCASRelocation &R) const override {
    // 1 << r_length; where r_length is in r_word1 depends on the endianness.
    if (IsLittleEndian)
      return 1 << ((R.Words[1] >> 25) & 3);
    return 1 << ((R.Words[1] >> 5) & 3);
  }

  const MCSymbol *getAtom(const MCFragment &F) const override {
    return F.getAtom();
  }

  Expected<SectionAddendPartitioning> getSectionAddendPartitioning(
      StringRef, ArrayRef<MCCASRelocation>) const override {
    return SectionAddendPartitioning::inRelocationOrder();
  }

  Error restoreSectionAddends(ArrayRef<MCCASRelocation> Relocs,
                              ArrayRef<char> Fragments, ArrayRef<char> Addends,
                              SmallVectorImpl<char> &Section) const override;

  Error materialize(const MCAssemblerRef &Asm,
                    MCCASReader &Reader) const override;

private:
  bool IsLittleEndian;
};
} // namespace

Error MachOFormatHandler::restoreSectionAddends(
    ArrayRef<MCCASRelocation> Relocs, ArrayRef<char> Fragments,
    ArrayRef<char> Addends, SmallVectorImpl<char> &Section) const {
  int64_t PrevOffset = -1;
  for (const MCCASRelocation &Reloc : Relocs) {
    uint32_t Offset = getRelocationOffset(Reloc);
    // Paired records at the same offset share the bytes they patch.
    if (PrevOffset == Offset)
      continue;
    auto Size = getRelocationSize(Reloc);
    if (!Size)
      return createStringError(inconvertibleErrorCode(),
                               "a section with addends has a relocation "
                               "of unknown size");

    assert(Offset >= Section.size() && "relocations are out of order");
    uint64_t Gap = Offset - Section.size();
    append_range(Section, Fragments.take_front(Gap));
    append_range(Section, Addends.take_front(*Size));
    Fragments = Fragments.drop_front(Gap);
    Addends = Addends.drop_front(*Size);
    PrevOffset = Offset;
  }
  append_range(Section, Fragments);
  assert(Addends.empty() &&
         "All addends for section not copied into final section buffer");
  return Error::success();
}

Error MachOFormatHandler::materialize(const MCAssemblerRef &Asm,
                                      MCCASReader &Reader) const {
  raw_ostream &OS = Reader.OS;
  uint64_t Written = 0;
  // MachOHeader.
  auto HeaderSize = materializeData<HeaderRef>(OS, Asm);
  if (!HeaderSize)
    return HeaderSize.takeError();
  Written += *HeaderSize;

  // SectionData.
  auto SectionDataRef = findSectionFromAsm<GroupRef>(Asm);
  if (!SectionDataRef)
    return SectionDataRef.takeError();
  auto SectionDataSize = SectionDataRef->materialize(Reader);
  if (!SectionDataSize)
    return SectionDataSize.takeError();
  Written += *SectionDataSize;

  // Add padding to pointer size.
  auto SectionDataPad = offsetToAlignment(
      Written, Reader.getTarget().isArch64Bit() ? Align(8) : Align(4));
  OS.write_zeros(SectionDataPad);

  for (auto &Sec : Reader.Relocations) {
    for (auto &Entry : llvm::reverse(Sec)) {
      support::endian::write<uint32_t>(OS, Entry.Words[0], Reader.getEndian());
      support::endian::write<uint32_t>(OS, Entry.Words[1], Reader.getEndian());
    }
  }

  if (auto Relocations = findSectionFromAsm<RelocationsRef>(Asm)) {
    auto RelocSize = Relocations->materialize(OS);
    if (!RelocSize)
      return RelocSize.takeError();
  } else
    consumeError(Relocations.takeError()); // Relocations can be missing.

  auto DCOrErr = materializeData<LinkEditRef>(OS, Asm);
  if (!DCOrErr)
    return DCOrErr.takeError();

  auto SymTableRef = findSectionFromAsm<SymbolTableRef>(Asm);
  if (!SymTableRef)
    return SymTableRef.takeError();
  auto SymbolTableSize = SymTableRef->materialize(Reader);
  if (!SymbolTableSize)
    return SymbolTableSize.takeError();

  return Error::success();
}

std::unique_ptr<MCCASFormatHandler>
mccasformats::v1::createMachOFormatHandler(bool IsLittleEndian) {
  return std::make_unique<MachOFormatHandler>(IsLittleEndian);
}
