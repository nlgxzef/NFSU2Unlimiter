#pragma once

struct PaintDatum : bTNode<PaintDatum>
{
	CarPart* ThePart;
	int field_0C;
	FEObject* pSwatch;
};
static_assert(sizeof(PaintDatum) == 0x14, "PaintDatum size");
static_assert(offsetof(PaintDatum, ThePart) == 0x8, "PaintDatum::ThePart");
static_assert(offsetof(PaintDatum, field_0C) == 0xC, "PaintDatum::field_0C");
static_assert(offsetof(PaintDatum, pSwatch) == 0x10, "PaintDatum::pSwatch");
