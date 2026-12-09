#include "stdio.h"
#include "InGameFunctions.h"
#include "includes\ini.h"

struct FEPackage
{
	BYTE _pad000[0xC];
	char* Name;
	BYTE _pad010[0x34];
	FEMinList Objects;
};
static_assert(offsetof(FEPackage, Name) == 0xC, "FEPackage::Name");
static_assert(offsetof(FEPackage, Objects) == 0x44, "FEPackage::Objects");

char ObjectName[64], ObjectPrefix[64];
char CloneName[64], ClonePrefix[64];
char FNGFixName[8], FNGChildName[8];

// 0x5557D4
bool __fastcall CloneObjectstoShowMoreItemsInMenu(FEPackage* package, void* edx_unused, DWORD* FEGameInterface)
{
	bool result = FEPackage_Startup((DWORD*)package, FEGameInterface);
	int i = 0;
	FEObject* CloneTarget, * CloneDest, * CloneTargetChild, * CloneChild, * CloneChildLast;

	auto FNGFixesPath = CurrentWorkingDirectory / "UnlimiterData" / "_FNGFixes.ini";
	mINI::INIFile FNGFixesINIFile(FNGFixesPath.string());
	mINI::INIStructure FNGFixesINI;
	FNGFixesINIFile.read(FNGFixesINI);

	int FNGFixesCount = mINI_ReadInteger(FNGFixesINI, "FNGFixes", "NumberOfFNGFixes", -1);
	if (FNGFixesCount == -1) return result;


	for (int FNGFixID = 1; FNGFixID <= FNGFixesCount; FNGFixID++)
	{
		sprintf(FNGFixName, "FNG%d", FNGFixID);
		if (stricmp(package->Name, mINI_ReadString(FNGFixesINI, FNGFixName, "FNGName", "")) == 0)
		{
			int NewNumberOfObjects = mINI_ReadInteger(FNGFixesINI, FNGFixName, "NumberOfObjects", -1);
			bool HasNumberSuffix = mINI_ReadInteger(FNGFixesINI, FNGFixName, "HasNumberSuffix", 1) != 0;

			sprintf(ObjectPrefix, mINI_ReadString(FNGFixesINI, FNGFixName, "ObjectPrefix", ""));

			if (HasNumberSuffix)
			{
				strcat(ObjectPrefix, "%d");

				// Get Last available object
				for (i = 1; i <= NewNumberOfObjects; i++)
				{
					sprintf(ObjectName, ObjectPrefix, i);
					CloneTarget = (FEObject*)FEPackage_FindObjectByHash((DWORD*)package, bStringHash(ObjectName));
					if (!CloneTarget)
					{
						i--;
						sprintf(ObjectName, ObjectPrefix, i);
						CloneTarget = (FEObject*)FEPackage_FindObjectByHash((DWORD*)package, bStringHash(ObjectName));
						break;
					}
				}
			}
			else
			{
				sprintf(ObjectName, ObjectPrefix);
				CloneTarget = (FEObject*)FEPackage_FindObjectByHash((DWORD*)package, bStringHash(ObjectName));
			}

			// Make enough clones of that object
			if (CloneTarget)
			{
				for (int j = 1; (i + j) <= NewNumberOfObjects; j++)
				{
					CloneDest = ((FEObject*(__thiscall*)(FEObject*, bool))((void**)CloneTarget->vtbl)[1])(CloneTarget, false); // FE...::Clone

					if (HasNumberSuffix) sprintf(ObjectName, ObjectPrefix, i + j);

					CloneDest->NameHash = bStringHash(ObjectName);
					CloneDest->Cached = nullptr; // Fix crash at FERenderObject::Clear
					//FEMinList_AddNode(&package->Objects, package->Objects.Tail, CloneDest);

					// Link the clone right after its source
					CloneDest->Prev = CloneTarget;
					CloneDest->Next = CloneTarget->Next;
					CloneTarget->Next = CloneDest;

					package->Objects.NumElements++;

					// Check for children if it's a group
					if ((DWORD)CloneDest->vtbl == _FEGroup_vtbl)
					{
						int ChildrenCount = ((FEGroup*)CloneDest)->Children.NumElements;
						CloneChild = ((FEGroup*)CloneDest)->Children.Head;
						CloneTargetChild = ((FEGroup*)CloneTarget)->Children.Head;
						CloneChildLast = ((FEGroup*)CloneDest)->Children.Tail;

						for (int c = 1; c <= ChildrenCount; c++)
						{
							if (CloneChild)
							{
								sprintf(FNGChildName, "Child%d", c);

								sprintf(ClonePrefix, mINI_ReadString(FNGFixesINI, FNGFixName, FNGChildName, ""));
								if (strcmp(ClonePrefix, ""))
								{
									strcat(ClonePrefix, "%d");
									sprintf(CloneName, ClonePrefix, i + j);
									CloneChild->NameHash = bStringHash(CloneName);
								}

								if (CloneChild == CloneChildLast) break;

								CloneChild = CloneChild->Next;
								CloneTargetChild = CloneTargetChild->Next;
							}
						}
					}

					// Clone the new object for the next one
					CloneTarget = CloneDest;
				}
			}

			FEPackage_ConnectObjectResources((DWORD*)package);
			//FEPackage_BuildMouseObjectStateList(FEPackage);
		}
	}

	return result;
}