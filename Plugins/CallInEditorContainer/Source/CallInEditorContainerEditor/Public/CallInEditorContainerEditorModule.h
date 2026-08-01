// Copyright 2026 - MegaPunk Games Inc. - All Rights Reserved


#pragma once

#include "BlueprintEditorModule.h"
#include "Modules/ModuleInterface.h"

class FCallInEditorContainerEditorModule : public IModuleInterface
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;

    void OnPostEngineInit();

private:
    void RegisterCustomPropertyTypeLayout(FName PropertyTypeName, const FOnGetPropertyTypeCustomizationInstance& PropertyTypeLayoutDelegate);
    void RegisterFunctionCustomization(UClass* FunctionClass, const FOnGetFunctionCustomizationInstance& Delegate);

    TSet<FName> RegisteredPropertyTypes;
    TMap<UClass*, FDelegateHandle> RegisteredFunctionHandles;
};
