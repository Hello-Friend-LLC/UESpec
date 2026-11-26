#pragma once

// HF: fork seam F1 (WI-1832). Lets a host plugin teach the compiler about widget parents that are not
// UUESpecWidgetBase / UUESpecActivatableWidgetBase (e.g. an AngelScript UserWidget). With no extension
// registered every hook falls back to the upstream behaviour. UESpec depends on no host module: hosts
// register from their own module startup.

#include "CoreMinimal.h"
#include "Compiler/UESpecCompilerTypes.h"

class FJsonObject;
class UClass;
class UFunction;
class UWidgetBlueprint;

class UESPECEDITOR_API IUESpecCompilerExtension
{
public:
	virtual ~IUESpecCompilerExtension() = default;

	/** Parent class for a spec; nullptr = no opinion (upstream kind -> base mapping). */
	virtual UClass* ResolveParentClass(const FString& Kind, const TSharedPtr<FJsonObject>& RootObject) { return nullptr; }

	/** true = accept a widget id the upstream ^[a-z][a-zA-Z0-9_]*$ rule rejects. */
	virtual bool IsValidWidgetId(const FString& WidgetId) { return false; }

	/** true = the blueprint is compiler-owned by this extension; OutSpecName is its spec name. */
	virtual bool IsOwned(const UWidgetBlueprint& WidgetBlueprint, FString& OutSpecName) { return false; }

	/** true = the ownership tags were stored for a parent the upstream CDO tags cannot reach. */
	virtual bool MarkOwned(UWidgetBlueprint& WidgetBlueprint, const FString& SpecName, const FString& SpecHash, const FString& Generator) { return false; }

	/** true = the owned blueprint was built from exactly this spec hash: the compile reports "unchanged" and neither rebuilds nor saves. */
	virtual bool IsUpToDate(const UWidgetBlueprint& WidgetBlueprint, const FString& SpecHash) { return false; }

	/** false = refuse the in-place rebuild (it would erase content the spec does not declare); OutReason goes in the error. */
	virtual bool CanRebuildInPlace(const UWidgetBlueprint& WidgetBlueprint, FString& OutReason) { return true; }

	/** true = this extension reset the compiler-owned defaults of a parent the upstream reset cannot reach. */
	virtual bool ResetCompilerOwnedDefaults(UWidgetBlueprint& WidgetBlueprint) { return false; }

	/** The function the event graph calls to fetch the view model; nullptr = no opinion. */
	virtual UFunction* ResolveViewModelGetter(UClass* ParentClass) { return nullptr; }

	/**
	 * Rewrites the parsed document before it is normalized, validated and hashed (e.g. expands host templates into plain
	 * widget nodes), so validation, the spec hash and the build all see the expanded tree. Append errors to OutResult; any
	 * error stops validation.
	 */
	virtual void PreNormalize(const TSharedPtr<FJsonObject>& RootObject, FUESpecCompilerResult& OutResult) {}

	/** Extra root-level validation (append errors to OutResult). */
	virtual void ValidateRoot(const TSharedPtr<FJsonObject>& RootObject, FUESpecCompilerResult& OutResult) {}

	/** After the tree, bindings and event graph are built, before save. false = fail the compile (add an error first). */
	virtual bool PostBuild(UWidgetBlueprint& WidgetBlueprint, const TSharedPtr<FJsonObject>& RootObject, FUESpecCompilerResult& OutResult) { return true; }
};

/** Registry of extensions; game thread / editor startup only. Registration order = query order, first answer wins. */
class UESPECEDITOR_API FUESpecCompilerExtensions
{
public:
	static void Register(IUESpecCompilerExtension* Extension);
	static void Unregister(IUESpecCompilerExtension* Extension);
	static const TArray<IUESpecCompilerExtension*>& GetAll();
};
