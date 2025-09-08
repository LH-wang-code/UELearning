// Fill out your copyright notice in the Description page of Project Settings.


#include "SCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "SInteractionActorComponent.h"
#include "Misc/AssertionMacros.h"
#include "SAttributeComponent.h"
#include "SActionComponent.h"
#include "SActionEffect.h"
#include "SActionEffect_Rage.h"
#include "Logging/LogMacros.h"
// Sets default values
ASCharacter::ASCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>("SpringArmComp");
	SpringArmComp->bUsePawnControlRotation = true;

	AttributeComp = CreateDefaultSubobject<USAttributeComponent>("AttributeComp");


	SpringArmComp->SetupAttachment(RootComponent);
	CameraComp = CreateDefaultSubobject<UCameraComponent>("CameraComp");
	CameraComp->SetupAttachment(SpringArmComp);

	InteractionComp = CreateDefaultSubobject<USInteractionActorComponent>("InteractionComp");
	ActionComp = CreateDefaultSubobject<USActionComponent>("ActionComp");
	GetCharacterMovement()->bOrientRotationToMovement = true;

	bUseControllerRotationYaw = false;
}

// Called when the game startsor when spawned
void ASCharacter::BeginPlay() 
{
	Super::BeginPlay();
	
}
void ASCharacter::MoveForward(float Value)
{ 

	 FRotator ControlRot=GetControlRotation();
	 ControlRot.Pitch = 0.0f;
	 ControlRot.Roll = 0.0f;

	AddMovementInput(ControlRot.Vector(), Value);
}
void ASCharacter::MoveRight(float Value)
{

	FRotator ControlRot = GetControlRotation();
	ControlRot.Pitch = 0.0f;
	ControlRot.Roll = 0.0f;
	FVector RightVector = FRotationMatrix(ControlRot).GetScaledAxis(EAxis::Y);



	AddMovementInput(RightVector, Value);
}
FVector ASCharacter::GetPawnViewLocation() const
{
	return CameraComp->GetComponentLocation();
}


void ASCharacter::HealSelf(float Value)
{
	AttributeComp->ApplyHealthChange(this, Value);

}
void ASCharacter::OnHealthChanged(AActor* InstigatorActor, USAttributeComponent* OwningComp, float NewHealth, float Delta)
{
	if (NewHealth <= 0.0f && Delta < 0.0f)
	{
		APlayerController* PC = Cast <APlayerController>(GetController());
		DisableInput(PC);
	}

	if (Delta < 0.0f&&NewHealth>0.0f)
	{
		UE_LOG(LogTemp,Log,TEXT("Succeed processed !!!!!!!!!!!!!!"))
		if (ActionComp && RageActionClass)
		{
			ActionComp->AddAction(this, RageActionClass);

		}
	}


}

void ASCharacter::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	AttributeComp->OnHealthChanged.AddDynamic(this, &ASCharacter::OnHealthChanged);
}

void ASCharacter::Jumping()
{
	Jump(); 
}
//void ASCharacter::StopJumping()
//{
//	StopJumping(); 
//}

// Called every frame
void ASCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ASCharacter::SprintStart()
{
	ActionComp->StartActionFromName(this, "Sprint");
}

void ASCharacter::SprintStop()
{
	ActionComp->StopActionFromName(this, "Sprint");
}

void ASCharacter::PrimaryAttack()
{
	if (!ActionComp)
	{
		UE_LOG(LogTemp, Error, TEXT("ActionComp is NULL in PrimaryAttack!"));
		return;
	}
	ActionComp->StartActionFromName(this, "PrimaryAttack");

}
//void ASCharacter::PrimaryAttack_TimeElapsed()
//{
//	//ensure断言，报错时可及时看到报错位置，always防止每一帧都报错
//	//if (ProjectileClass)
//	//{
//	//	FVector HandLocation = GetMesh()->GetSocketLocation("Muzzle_01");
//
//	//	FTransform SpawnTM = FTransform(GetControlRotation(), HandLocation);
//
//	//	FActorSpawnParameters SpawnParams;
//	//	//检查是否可以自行挪动
//	//	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
//	//	SpawnParams.Instigator = this;
//	//	GetWorld()->SpawnActor<AActor>(ProjectileClass, SpawnTM, SpawnParams);
//	//	
//	//}
//	SpawnProjectile(ProjectileClass);
//}

void ASCharacter::PrimaryInteraction()
{
	if (InteractionComp)
	{
		InteractionComp->PrimaryInteract();

	}
}

void ASCharacter::BlackHoleAttack()
{
	/*PlayAnimMontage(AttackAnim);
	GetWorldTimerManager().SetTimer(TimerHandle_BlackholeAttack, this, &ASCharacter::BlackholeAttack_TimeElapsed, 0.001f);*/
	ActionComp->StartActionFromName(this, "BlackHoleAttack");
}
//void ASCharacter::BlackholeAttack_TimeElapsed()
//{
//	SpawnProjectile(BlackHoleProjectileClass);
//
//}
void ASCharacter::Dash()
{
	//PlayAnimMontage(AttackAnim);
	//GetWorldTimerManager().SetTimer(TimerHandle_Dash, this, &ASCharacter::Dash_TimeElapsed, 0.2f);
	ActionComp->StartActionFromName(this, "Dash");
}
//void ASCharacter::Dash_TimeElapsed()
//{
//	SpawnProjectile(DashProjectileClass);
//
//}

//void ASCharacter::SpawnProjectile(TSubclassOf<AActor>ClassToSpawn)
//{
//	if (ensureAlways(ClassToSpawn))
//	{
//		
//		FVector HandLocation = GetMesh()->GetSocketLocation("Muzzle_01");
//		FActorSpawnParameters SpawnParams;
//		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
//		SpawnParams.Instigator = this;
//
//		FCollisionShape Shape;
//		Shape.SetSphere(20.0f);
//
//
//		FCollisionQueryParams Params;
//		Params.AddIgnoredActor(this);
//
//		FCollisionObjectQueryParams ObjParams;
//
//		ObjParams.AddObjectTypesToQuery(ECC_WorldDynamic);
//		ObjParams.AddObjectTypesToQuery(ECC_WorldStatic);
//		ObjParams.AddObjectTypesToQuery(ECC_Pawn);
//
//
//		FVector TraceStart = CameraComp->GetComponentLocation();
//
//		FVector TraceEnd= CameraComp->GetComponentLocation() + (GetControlRotation().Vector() * 5000);
//		
//		FHitResult Hit;
//
//		if (GetWorld()->SweepSingleByObjectType(Hit, TraceStart, TraceEnd, FQuat::Identity, ObjParams, Shape, Params))
//		{
//			TraceEnd = Hit.ImpactPoint;
//
//		}
//		FRotator ProjRotation = FRotationMatrix::MakeFromX(TraceEnd - HandLocation).Rotator();
//
//		FTransform SpawnTM = FTransform(ProjRotation, HandLocation);
//
//		GetWorld()->SpawnActor<AActor>(ClassToSpawn, SpawnTM, SpawnParams);
//
//	}
//}



// Called to bind functionality to input
void ASCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	//移动wasd
	PlayerInputComponent->BindAxis("MoveForward", this, &ASCharacter::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &ASCharacter::MoveRight);
	//旋转
	PlayerInputComponent->BindAxis("Turn", this, &APawn::AddControllerYawInput);
	PlayerInputComponent->BindAxis("LookUp", this, &APawn::AddControllerPitchInput);
	//碰撞
	PlayerInputComponent->BindAction("PrimaryAttack", IE_Pressed, this, &ASCharacter::PrimaryAttack);
	//跳跃
	PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ASCharacter::Jumping);
//	PlayerInputComponent->BindAction("Jump", IE_Released, this, &ASCharacter::StopJumping);

	//交互，用e键

	PlayerInputComponent->BindAction("PrimaryInteraction", IE_Pressed, this, &ASCharacter::PrimaryInteraction);
	PlayerInputComponent->BindAction("BlackholeAttack", IE_Pressed, this, &ASCharacter::BlackHoleAttack);
	PlayerInputComponent->BindAction("Dash", IE_Pressed, this, &ASCharacter::Dash);
	

	//冲刺
	PlayerInputComponent->BindAction("Sprint", IE_Pressed, this, &ASCharacter::SprintStart);
	PlayerInputComponent->BindAction("Sprint", IE_Released, this, &ASCharacter::SprintStop);



}