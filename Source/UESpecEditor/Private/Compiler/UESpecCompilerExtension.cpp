// HF: fork seam F1 (WI-1832), registry for IUESpecCompilerExtension.
#include "Compiler/UESpecCompilerExtension.h"

namespace
{
	TArray<IUESpecCompilerExtension*>& MutableExtensions()
	{
		static TArray<IUESpecCompilerExtension*> Extensions;
		return Extensions;
	}
}

void FUESpecCompilerExtensions::Register(IUESpecCompilerExtension* Extension)
{
	if (Extension)
	{
		MutableExtensions().AddUnique(Extension);
	}
}

void FUESpecCompilerExtensions::Unregister(IUESpecCompilerExtension* Extension)
{
	MutableExtensions().Remove(Extension);
}

const TArray<IUESpecCompilerExtension*>& FUESpecCompilerExtensions::GetAll()
{
	return MutableExtensions();
}
