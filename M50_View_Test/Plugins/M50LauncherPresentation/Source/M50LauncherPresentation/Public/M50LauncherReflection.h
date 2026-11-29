#pragma once
#include "CoreMinimal.h"
#include "UObject/UnrealType.h"
namespace M50Launcher
{
    inline FProperty* Property(const UStruct* Type, const FString& Prefix)
    {
        if (!Type) return nullptr;
        for (TFieldIterator<FProperty> It(Type); It; ++It)
            if (It->GetName() == Prefix || It->GetName().StartsWith(Prefix + TEXT("_"))) return *It;
        return nullptr;
    }
    inline double Number(const UStruct* Type, const void* Data, const FString& Name, double Default=0)
    {
        if (FNumericProperty* P=CastField<FNumericProperty>(Property(Type,Name)))
        {
            const void* V=P->ContainerPtrToValuePtr<void>(Data);
            return P->IsFloatingPoint() ? P->GetFloatingPointPropertyValue(V) : double(P->GetSignedIntPropertyValue(V));
        }
        return Default;
    }
    inline double Number(const UObject* O, const FString& N, double D=0) { return O ? Number(O->GetClass(),O,N,D) : D; }
    inline bool Flag(const UStruct* T, const void* D, const FString& N, bool Def=false)
    { if (FBoolProperty* P=CastField<FBoolProperty>(Property(T,N))) return P->GetPropertyValue_InContainer(D); return Def; }
    inline bool Flag(const UObject* O, const FString& N, bool D=false) { return O ? Flag(O->GetClass(),O,N,D) : D; }
    inline UObject* Object(const UStruct* T, const void* D, const FString& N)
    { if (FObjectPropertyBase* P=CastField<FObjectPropertyBase>(Property(T,N))) return P->GetObjectPropertyValue_InContainer(D); return nullptr; }
    inline UObject* Object(const UObject* O, const FString& N) { return O ? Object(O->GetClass(),O,N) : nullptr; }
    inline bool ClassStarts(const UObject* O, const TCHAR* Prefix)
    { for (const UClass* C=O?O->GetClass():nullptr; C; C=C->GetSuperClass()) if (C->GetName().StartsWith(Prefix)) return true; return false; }
}
