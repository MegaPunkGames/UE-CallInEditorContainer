// Copyright 2025-2026 - MegaPunk Games Inc. - All Rights Reserved

#pragma once

#include "IDetailCustomization.h"
#include "K2Node_FunctionEntry.h"

struct FContainerListItem
{
    FContainerListItem(const FString& InName, bool bInIsValid = true) : ContainerName(InName), bIsValid(bInIsValid) { }
    FSlateColor GetRenderColor() const
    {
        return FSlateColor(bIsValid ? FColor::White : FColor::Red);
    }

    FString ContainerName;
    bool bIsValid = true;
};

/**
 * 
 */
class FCallInEditorContainerBPFunctionDetails : public IDetailCustomization
{
public:
    static TSharedPtr<IDetailCustomization> MakeInstance(TSharedPtr<IBlueprintEditor> BlueprintEditor);

    FCallInEditorContainerBPFunctionDetails(const TWeakPtr<IBlueprintEditor>& InBlueprintEditor, TWeakObjectPtr<UBlueprint>&& InBlueprint) :
        BlueprintEditor(InBlueprintEditor), WeakBlueprint(MoveTemp(InBlueprint))
    {   
    }

    virtual void CustomizeDetails(IDetailLayoutBuilder& InDetailBuilder) override;

private:
    UK2Node_FunctionEntry* GetFunctionNode() const;
    TSharedPtr<FContainerListItem> BuildContainerNamesList(const FString& CurrentContainerName);

    bool HasConflictingCallInEditor() const;
    void SetContainerValue(UK2Node_FunctionEntry* FunctionNode, const FString& Value);
    void OnContainerSelectionChanged(TSharedPtr<FContainerListItem> ContainerName, ESelectInfo::Type SelectInfo);

    TWeakPtr<IBlueprintEditor> BlueprintEditor;
    TWeakObjectPtr<UBlueprint> WeakBlueprint;
    IDetailLayoutBuilder* DetailBuilder = nullptr;
    TArray<TSharedPtr<FContainerListItem>> ContainerNames;
};
