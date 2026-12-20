#pragma once

struct eModel : bTNode<eModel>
{
	unsigned int NameHash;
	eSolid* Solid;
	DWORD/*eReplacementTextureTable*/* pReplacementTextureTable;
	int NumReplacementTextures;

    void ReplaceLightMaterial(int NameHash, int LightMaterial)
    {
        eLightMaterialEntry* LightMaterialTable; // eax
        int NumLightMaterials; // ecx

        if (Solid)
        {
            if (LightMaterial)
            {
                LightMaterialTable = Solid->LightMaterialTable;
                NumLightMaterials = Solid->NumLightMaterials;
                if (NumLightMaterials > 0)
                {
                    do
                    {
                        if (LightMaterialTable->NameHash == NameHash)
                            LightMaterialTable->pLightMaterial = (DWORD*)LightMaterial;
                        LightMaterialTable++;
                        --NumLightMaterials;
                    } while (NumLightMaterials);
                }
            }
        }
    }

    void AttachReplacementTextureTable(DWORD* replacement_texture_table, int num_textures, int instance_index)
    {
        this->pReplacementTextureTable = replacement_texture_table;
        this->NumReplacementTextures = num_textures;
	}
};
static_assert(offsetof(eModel, Solid) == 0xC, "eModel::Solid");

void __fastcall eModel_ReplaceLightMaterial(eModel* deze, void* EDX_Unused, int NameHash, int LightMaterial)
{
    if (deze) // Check if there is actually a model to begin with (to work around crashes)
    {
        deze->ReplaceLightMaterial(NameHash, LightMaterial);
    }
}

void __fastcall eModel_AttachReplacementTextureTable(eModel* deze, void* EDX_Unused, DWORD* replacement_texture_table, int num_textures, int instance_index)
{
    if (deze) // Check if there is actually a model to begin with (to work around crashes)
    {
        deze->AttachReplacementTextureTable(replacement_texture_table, num_textures, instance_index);
    }
}