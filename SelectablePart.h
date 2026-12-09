#pragma once

struct SelectablePart : bTNode<SelectablePart>
{
	CarPart* ThePart;
	int field_0C;
};
static_assert(sizeof(SelectablePart) == 0x10, "SelectablePart size");
static_assert(offsetof(SelectablePart, ThePart) == 0x8, "SelectablePart::ThePart");
static_assert(offsetof(SelectablePart, field_0C) == 0xC, "SelectablePart::field_0C");
