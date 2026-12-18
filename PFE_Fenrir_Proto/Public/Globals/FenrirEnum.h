// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FenrirEnum.generated.h"

UENUM(BlueprintType)
enum EFenrirMovementMode : uint8
{
	CMOVE_Wall UMETA(DisplayName = "Wall"),
};

UENUM(BlueprintType)
enum EFenrirWallSide : uint8
{
	WALLSIDE_None UMETA(DisplayName = "WallNone"),
	WALLSIDE_Front UMETA(DisplayName = "WallFront"),
	WALLSIDE_Right UMETA(DisplayName = "WallRight"),
	WALLSIDE_Left UMETA(DisplayName = "WallLeft"),
};
