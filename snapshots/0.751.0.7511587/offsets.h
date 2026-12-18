/*
 * Dumped With: roblox-dumper 2.7
 * Created by: Jonah (jonahw on Discord)
 * Github: https://github.com/nopjo/roblox-dumper
 * Roblox Version: 0.751.0.7511587
 * Time Taken: 9204 ms (9.204000 seconds)
 * Total Offsets: 211
 */

#pragma once
#include <cstdint>

// clang-format off
namespace offsets {
    inline constexpr const char* roblox_version = "0.751.0.7511587";

    namespace Atmosphere {
        inline constexpr uintptr_t Color = 0xA0;
        inline constexpr uintptr_t Decay = 0xAC;
        inline constexpr uintptr_t Density = 0xB8;
        inline constexpr uintptr_t Glare = 0xBC;
        inline constexpr uintptr_t Haze = 0xC0;
        inline constexpr uintptr_t Offset = 0xC4;
    }

    namespace BasePart {
        inline constexpr uintptr_t CastShadow = 0x118;
        inline constexpr uintptr_t Color3 = 0x114;
        inline constexpr uintptr_t Locked = 0x119;
        inline constexpr uintptr_t Massless = 0x11A;
        inline constexpr uintptr_t Primitive = 0x168;
        inline constexpr uintptr_t Reflectance = 0xEC;
        inline constexpr uintptr_t Shape = 0x1A9;
        inline constexpr uintptr_t Transparency = 0x110;
    }

    namespace BloomEffect {
        inline constexpr uintptr_t Intensity = 0x9C;
        inline constexpr uintptr_t Size = 0xA0;
        inline constexpr uintptr_t Threshold = 0xA4;
    }

    namespace Camera {
        inline constexpr uintptr_t CFrame = 0xB8;
        inline constexpr uintptr_t FieldOfView = 0x120;
        inline constexpr uintptr_t Position = 0xDC;
        inline constexpr uintptr_t Rotation = 0xB8;
        inline constexpr uintptr_t ViewportInt16 = 0x27C;
        inline constexpr uintptr_t ViewportSize = 0x2BC;
    }

    namespace CharacterMesh {
        inline constexpr uintptr_t BaseTextureId = 0xB0;
        inline constexpr uintptr_t BodyPart = 0x118;
        inline constexpr uintptr_t MeshId = 0xD8;
        inline constexpr uintptr_t OverlayTextureId = 0x100;
    }

    namespace DataModel {
        inline constexpr uintptr_t CreatorId = 0x180;
        inline constexpr uintptr_t GameId = 0x188;
        inline constexpr uintptr_t JobId = 0x118;
        inline constexpr uintptr_t PlaceId = 0x190;
        inline constexpr uintptr_t Workspace = 0x150;
    }

    namespace FakeDataModel {
        inline constexpr uintptr_t Pointer = 0x7EF1198;
        inline constexpr uintptr_t RealDataModel = 0x1F8;
    }

    namespace GuiBase2D {
        inline constexpr uintptr_t AbsolutePosition = 0xF0;
        inline constexpr uintptr_t AbsoluteRotation = 0xD0;
        inline constexpr uintptr_t AbsoluteSize = 0xFC;
    }

    namespace GuiObject {
        inline constexpr uintptr_t Active = 0x340;
        inline constexpr uintptr_t AnchorPoint = 0x2F0;
        inline constexpr uintptr_t AutomaticSize = 0x2F8;
        inline constexpr uintptr_t BackgroundColor3 = 0x2D8;
        inline constexpr uintptr_t BackgroundTransparency = 0x2FC;
        inline constexpr uintptr_t BorderColor3 = 0x2E4;
        inline constexpr uintptr_t BorderMode = 0x300;
        inline constexpr uintptr_t BorderSizePixel = 0x304;
        inline constexpr uintptr_t ClipsDescendants = 0x341;
        inline constexpr uintptr_t GuiState = 0x310;
        inline constexpr uintptr_t Interactable = 0x343;
        inline constexpr uintptr_t LayoutOrder = 0x314;
        inline constexpr uintptr_t Position = 0x2A8;
        inline constexpr uintptr_t Rotation = 0xD0;
        inline constexpr uintptr_t Selectable = 0x344;
        inline constexpr uintptr_t SelectionOrder = 0x330;
        inline constexpr uintptr_t Size = 0x2C8;
        inline constexpr uintptr_t SizeConstraint = 0x338;
        inline constexpr uintptr_t Visible = 0x345;
        inline constexpr uintptr_t ZIndex = 0x33C;
    }

    namespace Humanoid {
        inline constexpr uintptr_t AutoJumpEnabled = 0x1BC;
        inline constexpr uintptr_t AutoRotate = 0x1BD;
        inline constexpr uintptr_t AutomaticScalingEnabled = 0x1BE;
        inline constexpr uintptr_t BreakJointsOnDeath = 0x1C0;
        inline constexpr uintptr_t CameraOffset = 0x100;
        inline constexpr uintptr_t DisplayDistanceType = 0x164;
        inline constexpr uintptr_t EvaluateStateMachine = 0x1C1;
        inline constexpr uintptr_t Health = 0x174;
        inline constexpr uintptr_t HealthDisplayDistance = 0x16C;
        inline constexpr uintptr_t HealthDisplayType = 0x170;
        inline constexpr uintptr_t HipHeight = 0x178;
        inline constexpr uintptr_t JumpHeight = 0x188;
        inline constexpr uintptr_t JumpPower = 0x18C;
        inline constexpr uintptr_t MaxHealth = 0x190;
        inline constexpr uintptr_t MaxSlopeAngle = 0x194;
        inline constexpr uintptr_t NameDisplayDistance = 0x198;
        inline constexpr uintptr_t NameOcclusion = 0x19C;
        inline constexpr uintptr_t RequiresNeck = 0x1C6;
        inline constexpr uintptr_t RigType = 0x1A8;
        inline constexpr uintptr_t SeatPart = 0xE0;
        inline constexpr uintptr_t Sit = 0x1C7;
        inline constexpr uintptr_t TargetPoint = 0x130;
        inline constexpr uintptr_t UseJumpPower = 0x1C9;
        inline constexpr uintptr_t WalkSpeed = 0x1B8;
        inline constexpr uintptr_t WalkSpeedCheck = 0x38C;
        inline constexpr uintptr_t WalkToPoint = 0x148;
    }

    namespace InputObject {
        inline constexpr uintptr_t MousePosition = 0xEC;
    }

    namespace Instance {
        inline constexpr uintptr_t ChildrenEnd = 0x8;
        inline constexpr uintptr_t ChildrenStart = 0x70;
        inline constexpr uintptr_t ClassDescriptor = 0x18;
        inline constexpr uintptr_t ClassName = 0x8;
        inline constexpr uintptr_t Name = 0x68;
        inline constexpr uintptr_t Parent = 0x60;
    }

    namespace Lighting {
        inline constexpr uintptr_t Ambient = 0xB8;
        inline constexpr uintptr_t Atmosphere = 0x1C8;
        inline constexpr uintptr_t Brightness = 0x104;
        inline constexpr uintptr_t ClockTime = 0xB0;
        inline constexpr uintptr_t ColorShift_Bottom = 0xC4;
        inline constexpr uintptr_t ColorShift_Top = 0xD0;
        inline constexpr uintptr_t EnvironmentDiffuseScale = 0x108;
        inline constexpr uintptr_t EnvironmentSpecularScale = 0x10C;
        inline constexpr uintptr_t ExposureCompensation = 0x110;
        inline constexpr uintptr_t FogColor = 0xDC;
        inline constexpr uintptr_t FogEnd = 0x118;
        inline constexpr uintptr_t FogStart = 0x11C;
        inline constexpr uintptr_t OutdoorAmbient = 0xE8;
        inline constexpr uintptr_t ShadowSoftness = 0x12C;
        inline constexpr uintptr_t Sky = 0x1B8;
    }

    namespace LightingParameters {
        inline constexpr uintptr_t GeographicLatitude = 0x120;
        inline constexpr uintptr_t LightColor = 0x14C;
        inline constexpr uintptr_t LightDirection = 0x158;
        inline constexpr uintptr_t SkyAmbient = 0x140;
        inline constexpr uintptr_t SkyAmbient2 = 0x124;
        inline constexpr uintptr_t Source = 0x164;
        inline constexpr uintptr_t TrueMoonPosition = 0x174;
        inline constexpr uintptr_t TrueSunPosition = 0x168;
    }

    namespace MaterialColors {
        inline constexpr uintptr_t Asphalt = 0x30;
        inline constexpr uintptr_t Basalt = 0x27;
        inline constexpr uintptr_t Brick = 0xF;
        inline constexpr uintptr_t Cobblestone = 0x33;
        inline constexpr uintptr_t Concrete = 0xC;
        inline constexpr uintptr_t CrackedLava = 0x2D;
        inline constexpr uintptr_t Glacier = 0x1B;
        inline constexpr uintptr_t Grass = 0x6;
        inline constexpr uintptr_t Ground = 0x2A;
        inline constexpr uintptr_t Ice = 0x36;
        inline constexpr uintptr_t LeafyGrass = 0x39;
        inline constexpr uintptr_t Limestone = 0x3F;
        inline constexpr uintptr_t Mud = 0x24;
        inline constexpr uintptr_t Pavement = 0x42;
        inline constexpr uintptr_t Rock = 0x18;
        inline constexpr uintptr_t Salt = 0x3C;
        inline constexpr uintptr_t Sand = 0x12;
        inline constexpr uintptr_t Sandstone = 0x21;
        inline constexpr uintptr_t Slate = 0x9;
        inline constexpr uintptr_t Snow = 0x1E;
        inline constexpr uintptr_t WoodPlanks = 0x15;
    }

    namespace MeshPart {
        inline constexpr uintptr_t MeshId = 0x2F0;
        inline constexpr uintptr_t TextureId = 0x318;
    }

    namespace MouseService {
        inline constexpr uintptr_t InputObject = 0xE8;
    }

    namespace Player {
        inline constexpr uintptr_t Character = 0x288;
        inline constexpr uintptr_t UserId = 0xB8;
    }

    namespace Players {
        inline constexpr uintptr_t LocalPlayer = 0x108;
    }

    namespace Primitive {
        inline constexpr uintptr_t AssemblyAngularVelocity = 0xEC;
        inline constexpr uintptr_t AssemblyLinearVelocity = 0xE0;
        inline constexpr uintptr_t CFrame = 0xB0;
        inline constexpr uintptr_t Material = 0x256;
        inline constexpr uintptr_t Orientation = 0xB0;
        inline constexpr uintptr_t Position = 0xD4;
        inline constexpr uintptr_t PrimitiveFlags = 0x1BE;
        inline constexpr uintptr_t Rotation = 0xB0;
        inline constexpr uintptr_t Size = 0x1C4;
    }

    namespace PrimitiveFlags {
        inline constexpr uintptr_t Anchored = 0x1;
        inline constexpr uintptr_t CanCollide = 0x2;
        inline constexpr uintptr_t CanTouch = 0x4;
    }

    namespace ProximityPrompt {
        inline constexpr uintptr_t Enabled = 0x126;
        inline constexpr uintptr_t HoldDuration = 0x110;
        inline constexpr uintptr_t KeyboardKeyCode = 0x114;
        inline constexpr uintptr_t MaxActivationDistance = 0x118;
        inline constexpr uintptr_t RequiresLineOfSight = 0x127;
    }

    namespace RenderView {
        inline constexpr uintptr_t LightingValid = 0x278;
        inline constexpr uintptr_t SkyboxValid = 0x28D;
    }

    namespace Seat {
        inline constexpr uintptr_t Occupant = 0x1E8;
    }

    namespace Sky {
        inline constexpr uintptr_t MoonAngularSize = 0x1EC;
        inline constexpr uintptr_t MoonTextureId = 0xB0;
        inline constexpr uintptr_t SkyboxBk = 0xD8;
        inline constexpr uintptr_t SkyboxDn = 0x100;
        inline constexpr uintptr_t SkyboxFt = 0x128;
        inline constexpr uintptr_t SkyboxLf = 0x150;
        inline constexpr uintptr_t SkyboxOrientation = 0x1E0;
        inline constexpr uintptr_t SkyboxRt = 0x178;
        inline constexpr uintptr_t SkyboxUp = 0x1A0;
        inline constexpr uintptr_t StarCount = 0x1F0;
        inline constexpr uintptr_t SunAngularSize = 0x1F4;
        inline constexpr uintptr_t SunTextureId = 0x1C8;
    }

    namespace SpecialMesh {
        inline constexpr uintptr_t MeshId = 0xE0;
        inline constexpr uintptr_t Offset = 0xA0;
        inline constexpr uintptr_t Scale = 0xAC;
        inline constexpr uintptr_t TextureId = 0x108;
    }

    namespace Team {
        inline constexpr uintptr_t TeamColor = 0xA0;
    }

    namespace Terrain {
        inline constexpr uintptr_t GrassLength = 0x208;
        inline constexpr uintptr_t MaterialColors = 0x4D8;
        inline constexpr uintptr_t WaterColor = 0x1F8;
        inline constexpr uintptr_t WaterReflectance = 0x210;
        inline constexpr uintptr_t WaterTransparency = 0x214;
        inline constexpr uintptr_t WaterWaveSize = 0x218;
        inline constexpr uintptr_t WaterWaveSpeed = 0x21C;
    }

    namespace Tool {
        inline constexpr uintptr_t CanBeDropped = 0x440;
        inline constexpr uintptr_t Enabled = 0x441;
        inline constexpr uintptr_t Grip = 0x410;
        inline constexpr uintptr_t GripForward = 0x428;
        inline constexpr uintptr_t GripPos = 0x434;
        inline constexpr uintptr_t GripRight = 0x410;
        inline constexpr uintptr_t GripUp = 0x41C;
        inline constexpr uintptr_t ManualActivationOnly = 0x442;
        inline constexpr uintptr_t RequiresHandle = 0x443;
    }

    namespace Value {
        inline constexpr uintptr_t Value = 0xA0;
    }

    namespace VehicleSeat {
        inline constexpr uintptr_t MaxSpeed = 0x1F8;
        inline constexpr uintptr_t Occupant = 0x1E0;
        inline constexpr uintptr_t SteerFloat = 0x1FC;
        inline constexpr uintptr_t ThrottleFloat = 0x200;
        inline constexpr uintptr_t Torque = 0x204;
        inline constexpr uintptr_t TurnSpeed = 0x208;
    }

    namespace VisualEngine {
        inline constexpr uintptr_t Dimensions = 0xB40;
        inline constexpr uintptr_t FakeDataModel = 0xB20;
        inline constexpr uintptr_t Pointer = 0x7A872C0;
        inline constexpr uintptr_t RenderView = 0xC80;
        inline constexpr uintptr_t ViewMatrix = 0x1E0;
    }

    namespace Workspace {
        inline constexpr uintptr_t CurrentCamera = 0x480;
        inline constexpr uintptr_t ReadOnlyGravity = 0x9A8;
        inline constexpr uintptr_t World = 0x3E8;
    }

    namespace World {
        inline constexpr uintptr_t Gravity = 0x290;
        inline constexpr uintptr_t Primitives = 0x2F8;
        inline constexpr uintptr_t WorldSteps = 0x890;
    }

} // namespace offsets
