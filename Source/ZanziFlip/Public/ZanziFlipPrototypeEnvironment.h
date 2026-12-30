#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ZanziFlipPrototypeEnvironment.generated.h"

class UStaticMesh;
class USceneComponent;
class UMaterialInterface;

UCLASS()
class ZANZIFLIP_API AZanziFlipPrototypeEnvironment : public AActor
{
    GENERATED_BODY()

public:
    AZanziFlipPrototypeEnvironment();

protected:
    virtual void BeginPlay() override;
    void BuildGreyboxEnvironment();
    void AddBlock(UStaticMesh* Mesh, const FVector& Location, const FVector& Scale,
        const FLinearColor& Color, bool bCollision = true);

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY()
    TObjectPtr<UStaticMesh> CubeMesh;

    UPROPERTY()
    TObjectPtr<UStaticMesh> PlaneMesh;

    UPROPERTY()
    TObjectPtr<UStaticMesh> CylinderMesh;

    UPROPERTY()
    TObjectPtr<UStaticMesh> SphereMesh;

    UPROPERTY()
    TObjectPtr<UMaterialInterface> BaseMaterial;
};
