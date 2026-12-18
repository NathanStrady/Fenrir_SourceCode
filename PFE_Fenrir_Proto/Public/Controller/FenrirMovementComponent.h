// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Globals/FenrirEnum.h"
#include "FenrirMovementComponent.generated.h"


UCLASS()
class PFE_FENRIR_PROTO_API UFenrirMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Config | Ray",
		meta=(ToolTip="Actors that rays will ignore"))
	TArray<AActor*> ActorsToIgnore;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Character Movement: Wall Run", meta=(ClampMin="20", ClampMax="75"))
	float WallDetectionRange = 25.f;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Character Movement: Wall Run")
	float WallDetectionRangeDuringWallRun = 100.f;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="CCharacter Movement: Wall Run", meta=(ClampMin="0", ClampMax="1"))
	float WallAngleTolerance = .3f;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Character Movement: Wall Run", meta=(ClampMin="100", ClampMax="1000", ForceUnits="cm/s"))
	float WallRunSpeed = 900.f;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Character Movement: Wall Run")
	float WallDistance = 50.f;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Character Movement: Wall Run")
	float WallHoverForce = 500.f;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Character Movement: Wall Run")
	float WallHoverDamp = 50.f;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Character Movement: Wall Run", meta=(ClampMin="0", ClampMax="1"))
	float WallRunGravityScale = 0.2f;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Character Movement: Wall Run")
	float WallRunJumpOffForce = 100.f;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Character Movement: Wall Run")
	float WallRunJumpHeight = 50.f;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Character Movement: Wall Run")
	float BrakingDecelerationWallRun;

	
	virtual void PhysWallRun(float deltaTime, int32 Iterations);
	virtual void PhysCustom(float deltaTime, int32 Iterations) override;
	
	virtual void OnMovementModeChanged(EMovementMode PreviousMovementMode, uint8 PreviousCustomMode) override;
	virtual void OnMovementUpdated(float DeltaSeconds, const FVector& OldLocation, const FVector& OldVelocity) override;
	
	virtual bool IsFalling() const override;
	bool IsWallRunning() const;

	void AttachToSurface(const FVector& Dir, const FHitResult& Hit, const float deltaTime);
	
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	virtual float GetMaxSpeed() const override;
	virtual float GetMaxAcceleration() const override;
	virtual float GetMaxBrakingDeceleration() const override;

	void SetWallRunning(bool wantToWallRun = false);
	void SetWallJump(bool wantToWallJump = false);

protected:
	bool IsCustomMovementNode(uint8 cm) const;
	
	bool CanWallSlide(TEnumAsByte<EFenrirWallSide>& Side) const;
	virtual bool CanAttemptJump() const override;

	void SetIgnoreWallCheck(float timer);
	void ResetIgnoreWallCheck();

	UPROPERTY(BlueprintReadWrite)
	TEnumAsByte<EFenrirWallSide> WallSide = WALLSIDE_None;

private:
	#pragma region Want To Boolean
	bool bWantToWallRun = false;
	bool bWantToWallSlide = false;
	bool bWantToWallJump = false;
	#pragma endregion
	
	#pragma region Ignore Check Boolean
	bool bIgnoreWallCheck = false;
	#pragma endregion
	
	FTimerHandle WallCheckTimerHandle;
	
	FHitResult WallHit; 
	FVector TargetVelocity = FVector::ZeroVector;
	FVector WallNormal = FVector::ZeroVector;
	FVector AttachDirection = FVector::ZeroVector;
	
	void execSetWallRunning(bool wantToWallRun);
	void execSetWallJump(bool wantToWallJump);
	
	

	

	
	
};
