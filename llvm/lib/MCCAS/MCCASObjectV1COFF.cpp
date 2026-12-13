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
#include "llvm/ADT/STLExtras.h"
#include "llvm/BinaryFormat/COFF.h"
#include "llvm/Support/EndianStream.h"
#include <algorithm>
#include <tuple>

using namespace llvm;
using namespace llvm::mccasformats::v1;

namespace {
struct AddendRange {
  uint64_t Offset;
  uint64_t Size;
};
using AddendRanges = SmallVector<AddendRange, 0>;

class COFFSectionAddendPartitioner final
    : public MCCASFormatHandler::SectionAddendPartitioner {
public:
  COFFSectionAddendPartitioner(StringRef SectionName, AddendRanges Ranges)
      : SectionName(SectionName), Ranges(std::move(Ranges)) {}

  Error extractFragmentAddends(uint64_t Offset, ArrayRef<char> Bytes,
                               SmallVectorImpl<char> &Remaining,
                               SmallVectorImpl<char> &Addends) override;
  Error checkAllAddendsExtracted() const override;

private:
  Error rangeOutsideFragment(uint64_t Offset) const;

  StringRef SectionName;
  AddendRanges Ranges;
  size_t NextRange = 0;
};

/// The relocation words are VirtualAddress, SymbolTableIndex and Type of
/// COFF::relocation.
class COFFFormatHandler final : public MCCASFormatHandler {
public:
  explicit COFFFormatHandler(Triple::ArchType Arch) : Arch(Arch) {}

  unsigned getNumRelocationWords() const override { return 3; }

  uint32_t getRelocationOffset(const MCCASRelocation &R) const override {
    return R.Words[0];
  }

  std::optional<unsigned>
  getRelocationSize(const MCCASRelocation &R) const override;

  RelEncodeLoc getDefaultRelocationLocation() const override {
    return RelEncodeLoc::Section;
  }

  bool isSupportedRelocationLocation(RelEncodeLoc Location) const override {
    return Location == RelEncodeLoc::Section;
  }

  Expected<SectionAddendPartitioning> getSectionAddendPartitioning(
      StringRef SectionName, ArrayRef<MCCASRelocation> Relocs) const override;

  Error restoreSectionAddends(ArrayRef<MCCASRelocation> Relocs,
                              ArrayRef<char> Fragments, ArrayRef<char> Addends,
                              SmallVectorImpl<char> &Section) const override;

  Error materialize(const MCAssemblerRef &Asm,
                    MCCASReader &Reader) const override;
  Error onSectionRelocations(raw_ostream &OS,
                             SectionRelocationLists Lists) const override;

private:
  Expected<AddendRanges>
  getSectionAddendRanges(ArrayRef<MCCASRelocation> Relocs) const;

  Triple::ArchType Arch;
};
} // namespace

std::optional<unsigned>
COFFFormatHandler::getRelocationSize(const MCCASRelocation &R) const {
  uint32_t Type = R.Words[2];
  switch (Arch) {
  case Triple::x86_64:
    switch (Type) {
    case COFF::IMAGE_REL_AMD64_ABSOLUTE:
      return 0;
    case COFF::IMAGE_REL_AMD64_SECREL7:
      return 1;
    case COFF::IMAGE_REL_AMD64_SECTION:
      return 2;
    case COFF::IMAGE_REL_AMD64_ADDR32:
    case COFF::IMAGE_REL_AMD64_ADDR32NB:
    case COFF::IMAGE_REL_AMD64_REL32:
    case COFF::IMAGE_REL_AMD64_REL32_1:
    case COFF::IMAGE_REL_AMD64_REL32_2:
    case COFF::IMAGE_REL_AMD64_REL32_3:
    case COFF::IMAGE_REL_AMD64_REL32_4:
    case COFF::IMAGE_REL_AMD64_REL32_5:
    case COFF::IMAGE_REL_AMD64_SECREL:
    case COFF::IMAGE_REL_AMD64_TOKEN:
    case COFF::IMAGE_REL_AMD64_SREL32:
    case COFF::IMAGE_REL_AMD64_SSPAN32:
      return 4;
    case COFF::IMAGE_REL_AMD64_ADDR64:
      return 8;
    }
    break;
  case Triple::aarch64:
    // Preserve the whole instruction for instruction relocations.
    switch (Type) {
    case COFF::IMAGE_REL_ARM64_ABSOLUTE:
      return 0;
    case COFF::IMAGE_REL_ARM64_SECTION:
      return 2;
    case COFF::IMAGE_REL_ARM64_ADDR32:
    case COFF::IMAGE_REL_ARM64_ADDR32NB:
    case COFF::IMAGE_REL_ARM64_BRANCH26:
    case COFF::IMAGE_REL_ARM64_PAGEBASE_REL21:
    case COFF::IMAGE_REL_ARM64_REL21:
    case COFF::IMAGE_REL_ARM64_PAGEOFFSET_12A:
    case COFF::IMAGE_REL_ARM64_PAGEOFFSET_12L:
    case COFF::IMAGE_REL_ARM64_SECREL:
    case COFF::IMAGE_REL_ARM64_SECREL_LOW12A:
    case COFF::IMAGE_REL_ARM64_SECREL_HIGH12A:
    case COFF::IMAGE_REL_ARM64_SECREL_LOW12L:
    case COFF::IMAGE_REL_ARM64_TOKEN:
    case COFF::IMAGE_REL_ARM64_BRANCH19:
    case COFF::IMAGE_REL_ARM64_BRANCH14:
    case COFF::IMAGE_REL_ARM64_REL32:
      return 4;
    case COFF::IMAGE_REL_ARM64_ADDR64:
      return 8;
    }
    break;
  default:
    break;
  }
  return std::nullopt;
}

Expected<AddendRanges> COFFFormatHandler::getSectionAddendRanges(
    ArrayRef<MCCASRelocation> Relocs) const {
  AddendRanges Ranges;
  for (const MCCASRelocation &R : Relocs) {
    std::optional<unsigned> Size = getRelocationSize(R);
    if (!Size)
      return createStringError(inconvertibleErrorCode(),
                               "a section with addends has a relocation of "
                               "unknown size");
    if (*Size)
      Ranges.push_back({getRelocationOffset(R), *Size});
  }
  llvm::sort(Ranges, [](const AddendRange &A, const AddendRange &B) {
    return std::tie(A.Offset, A.Size) < std::tie(B.Offset, B.Size);
  });
  AddendRanges Merged;
  for (const AddendRange &R : Ranges) {
    if (!Merged.empty() &&
        R.Offset < Merged.back().Offset + Merged.back().Size) {
      uint64_t End = std::max(Merged.back().Offset + Merged.back().Size,
                              R.Offset + R.Size);
      Merged.back().Size = End - Merged.back().Offset;
      continue;
    }
    Merged.push_back(R);
  }
  return Merged;
}

Error COFFSectionAddendPartitioner::rangeOutsideFragment(uint64_t Offset) const {
  return createStringError(inconvertibleErrorCode(),
                           "the relocation addend at offset " + Twine(Offset) +
                               " of section " + SectionName +
                               " is not inside the data of a fragment");
}

Error COFFSectionAddendPartitioner::extractFragmentAddends(
    uint64_t Offset, ArrayRef<char> Bytes, SmallVectorImpl<char> &Remaining,
    SmallVectorImpl<char> &Addends) {
  uint64_t End = Offset + Bytes.size();
  size_t Cursor = 0;
  for (; NextRange < Ranges.size() && Ranges[NextRange].Offset < End;
       ++NextRange) {
    const AddendRange &R = Ranges[NextRange];
    if (R.Offset < Offset || R.Offset + R.Size > End)
      return rangeOutsideFragment(R.Offset);
    size_t Start = R.Offset - Offset;
    append_range(Remaining, Bytes.slice(Cursor, Start - Cursor));
    append_range(Addends, Bytes.slice(Start, R.Size));
    Cursor = Start + R.Size;
  }
  append_range(Remaining, Bytes.drop_front(Cursor));
  return Error::success();
}

Error COFFSectionAddendPartitioner::checkAllAddendsExtracted() const {
  if (NextRange != Ranges.size())
    return rangeOutsideFragment(Ranges[NextRange].Offset);
  return Error::success();
}

Expected<MCCASFormatHandler::SectionAddendPartitioning>
COFFFormatHandler::getSectionAddendPartitioning(
    StringRef SectionName, ArrayRef<MCCASRelocation> Relocs) const {
  auto Ranges = getSectionAddendRanges(Relocs);
  if (!Ranges)
    return Ranges.takeError();
  return SectionAddendPartitioning::withPartitioner(
      std::make_unique<COFFSectionAddendPartitioner>(SectionName,
                                                   std::move(*Ranges)));
}

Error COFFFormatHandler::restoreSectionAddends(
    ArrayRef<MCCASRelocation> Relocs, ArrayRef<char> Fragments,
    ArrayRef<char> Addends, SmallVectorImpl<char> &Section) const {
  auto Ranges = getSectionAddendRanges(Relocs);
  if (!Ranges)
    return Ranges.takeError();

  for (const AddendRange &R : *Ranges) {
    uint64_t Gap = R.Offset - Section.size();
    if (R.Offset < Section.size() || Gap > Fragments.size() ||
        R.Size > Addends.size())
      return createStringError(inconvertibleErrorCode(),
                               "the relocation addends don't fit the "
                               "section data");
    append_range(Section, Fragments.take_front(Gap));
    append_range(Section, Addends.take_front(R.Size));
    Fragments = Fragments.drop_front(Gap);
    Addends = Addends.drop_front(R.Size);
  }
  append_range(Section, Fragments);
  assert(Addends.empty() &&
         "All addends for section not copied into final section buffer");
  return Error::success();
}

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
mccasformats::v1::createCOFFFormatHandler(Triple::ArchType Arch) {
  return std::make_unique<COFFFormatHandler>(Arch);
}
