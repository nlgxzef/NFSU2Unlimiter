#pragma once

struct FEMinList
{
	void* vtbl;
	unsigned int NumElements;
	FEObject* Head;
	FEObject* Tail;
};
static_assert(sizeof(FEMinList) == 0x10, "FEMinList size");
