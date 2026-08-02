// Copyright 2026 - MegaPunk Games Inc. - All Rights Reserved


#include "CallInEditorContainerEditorModule.h"

#include "Modules/ModuleManager.h"
#include "BlueprintEditorModule.h"
#include "K2Node_FunctionEntry.h"
#include "CallInEditorContainerDetails.h"
#include "CallInEditorContainerBPFunctionDetails.h"
#include "CallInEditorContainerBPDetails.h"

IMPLEMENT_MODULE(FCallInEditorContainerEditorModule, CallInEditorContainerEditor );

const FName PropertyEditorModuleName("PropertyEditor");
const FName BlueprintEditorModuleName("Kismet");

void FCallInEditorContainerEditorModule::StartupModule()
{
#if ENGINE_MAJOR_VERSION > 5 || (ENGINE_MAJOR_VERSION == 5 && ENGINE_MINOR_VERSION >= 8)
    FCoreDelegates::GetOnPostEngineInit().AddRaw(this, &FCallInEditorContainerEditorModule::OnPostEngineInit);
#else
    FCoreDelegates::OnPostEngineInit.AddRaw(this, &FCallInEditorContainerEditorModule::OnPostEngineInit);
#endif
}

void FCallInEditorContainerEditorModule::ShutdownModule()
{
    // Unregister all structures
    if (FModuleManager::Get().IsModuleLoaded(PropertyEditorModuleName))
    {
        FPropertyEditorModule& PropertyModule = FModuleManager::GetModuleChecked<FPropertyEditorModule>(PropertyEditorModuleName);
    
        for (TSet<FName>::TConstIterator It = RegisteredPropertyTypes.CreateConstIterator(); It; ++It)
        {
            if(It->IsValid())
            {
                PropertyModule.UnregisterCustomPropertyTypeLayout(*It);
            }
        }

        RegisteredPropertyTypes.Reset();
        PropertyModule.NotifyCustomizationModuleChanged();
    }
    
    // Unregister all functions
    if (FModuleManager::Get().IsModuleLoaded(PropertyEditorModuleName))
    {
        FBlueprintEditorModule* BlueprintEditorModule = FModuleManager::GetModulePtr<FBlueprintEditorModule>(BlueprintEditorModuleName);
        if (BlueprintEditorModule != nullptr)
        {
            for (auto It = RegisteredVariableHandles.CreateConstIterator(); It; ++It)
            {
                BlueprintEditorModule->UnregisterVariableCustomization(It.Key(), It.Value());
            }

            for (auto It = RegisteredFunctionHandles.CreateConstIterator(); It; ++It)
            {
                BlueprintEditorModule->UnregisterFunctionCustomization(It.Key(), It.Value());
            }
        }

        RegisteredVariableHandles.Reset();
        RegisteredFunctionHandles.Reset();
    }
}

void FCallInEditorContainerEditorModule::OnPostEngineInit()
{
#if ENGINE_MAJOR_VERSION > 5 || (ENGINE_MAJOR_VERSION == 5 && ENGINE_MINOR_VERSION >= 8)
    FCoreDelegates::GetOnPostEngineInit().RemoveAll(this);
#else
    FCoreDelegates::OnPostEngineInit.RemoveAll(this);
#endif

    RegisterCustomPropertyTypeLayout(TEXT("CallInEditorContainer"), FOnGetPropertyTypeCustomizationInstance::CreateStatic(&FCallInEditorContainerDetails::MakeInstance));
    RegisterVariableCustomization(FProperty::StaticClass(), FOnGetVariableCustomizationInstance::CreateStatic(&FCallInEditorContainerBPDetails::MakeInstance));
    RegisterFunctionCustomization(UK2Node_FunctionEntry::StaticClass(), FOnGetFunctionCustomizationInstance::CreateStatic(&FCallInEditorContainerBPFunctionDetails::MakeInstance));
}

void FCallInEditorContainerEditorModule::RegisterCustomPropertyTypeLayout(FName PropertyTypeName, const FOnGetPropertyTypeCustomizationInstance& PropertyTypeLayoutDelegate)
{
    check(PropertyTypeName != NAME_None);

    if (FModuleManager::Get().IsModuleLoaded(PropertyEditorModuleName))
    {
        FPropertyEditorModule& PropertyModule = FModuleManager::GetModuleChecked<FPropertyEditorModule>(PropertyEditorModuleName);

        PropertyModule.RegisterCustomPropertyTypeLayout(PropertyTypeName, PropertyTypeLayoutDelegate);
        RegisteredPropertyTypes.Add(PropertyTypeName);
    }
}

void FCallInEditorContainerEditorModule::RegisterVariableCustomization(FFieldClass* VariableClass, const FOnGetVariableCustomizationInstance& Delegate)
{
    check(VariableClass != nullptr);

    if (FModuleManager::Get().IsModuleLoaded(PropertyEditorModuleName))
    {
        FBlueprintEditorModule& BlueprintEditorModule = FModuleManager::GetModuleChecked<FBlueprintEditorModule>(BlueprintEditorModuleName);

        FDelegateHandle FunctionCustomizationHandle = BlueprintEditorModule.RegisterVariableCustomization(VariableClass, Delegate);
        RegisteredVariableHandles.Add(VariableClass, FunctionCustomizationHandle);
    }
}

void FCallInEditorContainerEditorModule::RegisterFunctionCustomization(UClass* FunctionClass, const FOnGetFunctionCustomizationInstance& Delegate)
{
    check(FunctionClass != nullptr);

    if (FModuleManager::Get().IsModuleLoaded(PropertyEditorModuleName))
    {
        FBlueprintEditorModule& BlueprintEditorModule = FModuleManager::GetModuleChecked<FBlueprintEditorModule>(BlueprintEditorModuleName);

        FDelegateHandle FunctionCustomizationHandle = BlueprintEditorModule.RegisterFunctionCustomization(FunctionClass, Delegate);
        RegisteredFunctionHandles.Add(FunctionClass, FunctionCustomizationHandle);
    }
}
