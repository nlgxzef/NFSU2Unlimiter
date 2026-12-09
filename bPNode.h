#pragma once

struct bPNode : bTNode<bPNode>
{
	void* Object;
};
static_assert(sizeof(bPNode) == 0xC, "bPNode size");
static_assert(offsetof(bPNode, Object) == 0x8, "bPNode::Object");
