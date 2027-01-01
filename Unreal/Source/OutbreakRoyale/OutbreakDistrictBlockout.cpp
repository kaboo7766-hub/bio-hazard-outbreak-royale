#include "OutbreakDistrictBlockout.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AOutbreakDistrictBlockout::AOutbreakDistrictBlockout()
{
    PrimaryActorTick.bCanEverTick = false;
    Ground = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Ground"));
    SetRootComponent(Ground);
    Roads = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Roads")); Roads->SetupAttachment(Ground);
    Buildings = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Buildings")); Buildings->SetupAttachment(Ground);
    Rubble = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Rubble")); Rubble->SetupAttachment(Ground);
    VehicleBodies = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("VehicleBodies")); VehicleBodies->SetupAttachment(Ground);
    VehicleCabins = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("VehicleCabins")); VehicleCabins->SetupAttachment(Ground);
    VehicleWheels = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("VehicleWheels")); VehicleWheels->SetupAttachment(Ground);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded())
    {
        Ground->SetStaticMesh(CubeMesh.Object); Roads->SetStaticMesh(CubeMesh.Object);
        Buildings->SetStaticMesh(CubeMesh.Object); Rubble->SetStaticMesh(CubeMesh.Object);
        VehicleBodies->SetStaticMesh(CubeMesh.Object); VehicleCabins->SetStaticMesh(CubeMesh.Object);
        VehicleWheels->SetStaticMesh(CubeMesh.Object);
    }
    for (UInstancedStaticMeshComponent* C : {Ground, Roads, Buildings, Rubble, VehicleBodies, VehicleCabins, VehicleWheels})
    {
        C->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
        C->SetCollisionResponseToAllChannels(ECR_Block);
    }
}
void AOutbreakDistrictBlockout::AddBox(UInstancedStaticMeshComponent* C, const FVector& P, const FVector& S, float Yaw) const
{
    if (C) C->AddInstance(FTransform(FRotator(0, Yaw, 0), P * LayoutScale, S * LayoutScale));
}
void AOutbreakDistrictBlockout::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    for (UInstancedStaticMeshComponent* C : {Ground, Roads, Buildings, Rubble, VehicleBodies, VehicleCabins, VehicleWheels}) C->ClearInstances();
    AddBox(Ground, FVector(0,0,-35), FVector(1200,1200,40));
    AddBox(Roads, FVector(0,0,-8), FVector(1200,145,12));
    AddBox(Roads, FVector(0,0,-7), FVector(145,1200,12));
    AddBox(Roads, FVector(0,360,-9), FVector(1200,90,12));
    AddBox(Roads, FVector(0,-360,-9), FVector(1200,90,12));
    AddBox(Buildings, FVector(-360,250,110), FVector(155,145,145));
    AddBox(Buildings, FVector(-360,250,285), FVector(155,145,30), -4);
    AddBox(Buildings, FVector(360,250,145), FVector(170,150,190));
    AddBox(Buildings, FVector(360,250,370), FVector(170,150,35), 3);
    AddBox(Buildings, FVector(-360,-250,95), FVector(155,150,125));
    AddBox(Buildings, FVector(360,-250,180), FVector(170,150,220));
    AddBox(Buildings, FVector(0,500,85), FVector(145,105,110));
    AddBox(Buildings, FVector(0,-500,125), FVector(145,105,160));
    AddBox(Rubble, FVector(-185,85,12), FVector(65,38,18), 18);
    AddBox(Rubble, FVector(-240,115,18), FVector(42,28,24), -12);
    AddBox(Rubble, FVector(210,95,14), FVector(78,42,20), -20);
    AddBox(Rubble, FVector(275,125,10), FVector(45,32,14), 25);
    AddBox(Rubble, FVector(-170,-115,16), FVector(85,34,22), 12);
    AddBox(Rubble, FVector(195,-130,20), FVector(55,40,28), -8);
    AddBox(Rubble, FVector(-480,5,18), FVector(48,75,24), 35);
    AddBox(Rubble, FVector(470,-10,15), FVector(58,70,20), -25);
    AddBox(Rubble, FVector(80,430,18), FVector(65,42,22), 15);
    AddBox(Rubble, FVector(-90,-430,20), FVector(72,44,25), -10);
    const FVector Spots[] = {FVector(-230,-65,28),FVector(250,70,28),FVector(-40,245,28),FVector(80,-235,28),FVector(-520,310,28),FVector(520,-300,28)};
    const float Yaws[] = {8,172,90,-82,12,185};
    for (int32 I=0; I<UE_ARRAY_COUNT(Spots); ++I)
    {
        const FVector P=Spots[I]; const float Y=Yaws[I];
        AddBox(VehicleBodies,P,FVector(78,34,17),Y);
        AddBox(VehicleCabins,P+FVector(0,0,25),FVector(39,29,13),Y);
        const FRotationMatrix R(FRotator(0,Y,0));
        for (float X : {-48.0f,48.0f}) for (float Side : {-31.0f,31.0f})
            AddBox(VehicleWheels,P+R.GetUnitAxis(EAxis::X)*X+R.GetUnitAxis(EAxis::Y)*Side-FVector(0,0,8),FVector(15,6,13),Y);
    }
}
