// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputAction.h"
#include "GameFramework/PlayerController.h"
#include "PC_Fenrir.generated.h"

class UInputMappingContext;
/**
 * 
 */
UCLASS()
class PFE_FENRIR_PROTO_API APC_Fenrir : public APlayerController
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category ="Input|Input Mappings")
	TArray<UInputMappingContext*> DefaultMappingContexts;
	
	

private:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	
};
