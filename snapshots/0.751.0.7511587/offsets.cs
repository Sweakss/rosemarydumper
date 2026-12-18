/*
 * Dumped With: roblox-dumper 2.7
 * Created by: Jonah (jonahw on Discord)
 * Github: https://github.com/nopjo/roblox-dumper
 * Roblox Version: 0.751.0.7511587
 * Time Taken: 9204 ms (9.204000 seconds)
 * Total Offsets: 211
 */

using System;

namespace RobloxOffsets
{
    public static class Metadata
    {
        public const string RobloxVersion = "0.751.0.7511587";
    }

    public static class Atmosphere
    {
        public const ulong Color = 0xA0;
        public const ulong Decay = 0xAC;
        public const ulong Density = 0xB8;
        public const ulong Glare = 0xBC;
        public const ulong Haze = 0xC0;
        public const ulong Offset = 0xC4;
    }

    public static class BasePart
    {
        public const ulong CastShadow = 0x118;
        public const ulong Color3 = 0x114;
        public const ulong Locked = 0x119;
        public const ulong Massless = 0x11A;
        public const ulong Primitive = 0x168;
        public const ulong Reflectance = 0xEC;
        public const ulong Shape = 0x1A9;
        public const ulong Transparency = 0x110;
    }

    public static class BloomEffect
    {
        public const ulong Intensity = 0x9C;
        public const ulong Size = 0xA0;
        public const ulong Threshold = 0xA4;
    }

    public static class Camera
    {
        public const ulong CFrame = 0xB8;
        public const ulong FieldOfView = 0x120;
        public const ulong Position = 0xDC;
        public const ulong Rotation = 0xB8;
        public const ulong ViewportInt16 = 0x27C;
        public const ulong ViewportSize = 0x2BC;
    }

    public static class CharacterMesh
    {
        public const ulong BaseTextureId = 0xB0;
        public const ulong BodyPart = 0x118;
        public const ulong MeshId = 0xD8;
        public const ulong OverlayTextureId = 0x100;
    }

    public static class DataModel
    {
        public const ulong CreatorId = 0x180;
        public const ulong GameId = 0x188;
        public const ulong JobId = 0x118;
        public const ulong PlaceId = 0x190;
        public const ulong Workspace = 0x150;
    }

    public static class FakeDataModel
    {
        public const ulong Pointer = 0x7EF1198;
        public const ulong RealDataModel = 0x1F8;
    }

    public static class GuiBase2D
    {
        public const ulong AbsolutePosition = 0xF0;
        public const ulong AbsoluteRotation = 0xD0;
        public const ulong AbsoluteSize = 0xFC;
    }

    public static class GuiObject
    {
        public const ulong Active = 0x340;
        public const ulong AnchorPoint = 0x2F0;
        public const ulong AutomaticSize = 0x2F8;
        public const ulong BackgroundColor3 = 0x2D8;
        public const ulong BackgroundTransparency = 0x2FC;
        public const ulong BorderColor3 = 0x2E4;
        public const ulong BorderMode = 0x300;
        public const ulong BorderSizePixel = 0x304;
        public const ulong ClipsDescendants = 0x341;
        public const ulong GuiState = 0x310;
        public const ulong Interactable = 0x343;
        public const ulong LayoutOrder = 0x314;
        public const ulong Position = 0x2A8;
        public const ulong Rotation = 0xD0;
        public const ulong Selectable = 0x344;
        public const ulong SelectionOrder = 0x330;
        public const ulong Size = 0x2C8;
        public const ulong SizeConstraint = 0x338;
        public const ulong Visible = 0x345;
        public const ulong ZIndex = 0x33C;
    }

    public static class Humanoid
    {
        public const ulong AutoJumpEnabled = 0x1BC;
        public const ulong AutoRotate = 0x1BD;
        public const ulong AutomaticScalingEnabled = 0x1BE;
        public const ulong BreakJointsOnDeath = 0x1C0;
        public const ulong CameraOffset = 0x100;
        public const ulong DisplayDistanceType = 0x164;
        public const ulong EvaluateStateMachine = 0x1C1;
        public const ulong Health = 0x174;
        public const ulong HealthDisplayDistance = 0x16C;
        public const ulong HealthDisplayType = 0x170;
        public const ulong HipHeight = 0x178;
        public const ulong JumpHeight = 0x188;
        public const ulong JumpPower = 0x18C;
        public const ulong MaxHealth = 0x190;
        public const ulong MaxSlopeAngle = 0x194;
        public const ulong NameDisplayDistance = 0x198;
        public const ulong NameOcclusion = 0x19C;
        public const ulong RequiresNeck = 0x1C6;
        public const ulong RigType = 0x1A8;
        public const ulong SeatPart = 0xE0;
        public const ulong Sit = 0x1C7;
        public const ulong TargetPoint = 0x130;
        public const ulong UseJumpPower = 0x1C9;
        public const ulong WalkSpeed = 0x1B8;
        public const ulong WalkSpeedCheck = 0x38C;
        public const ulong WalkToPoint = 0x148;
    }

    public static class InputObject
    {
        public const ulong MousePosition = 0xEC;
    }

    public static class Instance
    {
        public const ulong ChildrenEnd = 0x8;
        public const ulong ChildrenStart = 0x70;
        public const ulong ClassDescriptor = 0x18;
        public const ulong ClassName = 0x8;
        public const ulong Name = 0x68;
        public const ulong Parent = 0x60;
    }

    public static class Lighting
    {
        public const ulong Ambient = 0xB8;
        public const ulong Atmosphere = 0x1C8;
        public const ulong Brightness = 0x104;
        public const ulong ClockTime = 0xB0;
        public const ulong ColorShift_Bottom = 0xC4;
        public const ulong ColorShift_Top = 0xD0;
        public const ulong EnvironmentDiffuseScale = 0x108;
        public const ulong EnvironmentSpecularScale = 0x10C;
        public const ulong ExposureCompensation = 0x110;
        public const ulong FogColor = 0xDC;
        public const ulong FogEnd = 0x118;
        public const ulong FogStart = 0x11C;
        public const ulong OutdoorAmbient = 0xE8;
        public const ulong ShadowSoftness = 0x12C;
        public const ulong Sky = 0x1B8;
    }

    public static class LightingParameters
    {
        public const ulong GeographicLatitude = 0x120;
        public const ulong LightColor = 0x14C;
        public const ulong LightDirection = 0x158;
        public const ulong SkyAmbient = 0x140;
        public const ulong SkyAmbient2 = 0x124;
        public const ulong Source = 0x164;
        public const ulong TrueMoonPosition = 0x174;
        public const ulong TrueSunPosition = 0x168;
    }

    public static class MaterialColors
    {
        public const ulong Asphalt = 0x30;
        public const ulong Basalt = 0x27;
        public const ulong Brick = 0xF;
        public const ulong Cobblestone = 0x33;
        public const ulong Concrete = 0xC;
        public const ulong CrackedLava = 0x2D;
        public const ulong Glacier = 0x1B;
        public const ulong Grass = 0x6;
        public const ulong Ground = 0x2A;
        public const ulong Ice = 0x36;
        public const ulong LeafyGrass = 0x39;
        public const ulong Limestone = 0x3F;
        public const ulong Mud = 0x24;
        public const ulong Pavement = 0x42;
        public const ulong Rock = 0x18;
        public const ulong Salt = 0x3C;
        public const ulong Sand = 0x12;
        public const ulong Sandstone = 0x21;
        public const ulong Slate = 0x9;
        public const ulong Snow = 0x1E;
        public const ulong WoodPlanks = 0x15;
    }

    public static class MeshPart
    {
        public const ulong MeshId = 0x2F0;
        public const ulong TextureId = 0x318;
    }

    public static class MouseService
    {
        public const ulong InputObject = 0xE8;
    }

    public static class Player
    {
        public const ulong Character = 0x288;
        public const ulong UserId = 0xB8;
    }

    public static class Players
    {
        public const ulong LocalPlayer = 0x108;
    }

    public static class Primitive
    {
        public const ulong AssemblyAngularVelocity = 0xEC;
        public const ulong AssemblyLinearVelocity = 0xE0;
        public const ulong CFrame = 0xB0;
        public const ulong Material = 0x256;
        public const ulong Orientation = 0xB0;
        public const ulong Position = 0xD4;
        public const ulong PrimitiveFlags = 0x1BE;
        public const ulong Rotation = 0xB0;
        public const ulong Size = 0x1C4;
    }

    public static class PrimitiveFlags
    {
        public const ulong Anchored = 0x1;
        public const ulong CanCollide = 0x2;
        public const ulong CanTouch = 0x4;
    }

    public static class ProximityPrompt
    {
        public const ulong Enabled = 0x126;
        public const ulong HoldDuration = 0x110;
        public const ulong KeyboardKeyCode = 0x114;
        public const ulong MaxActivationDistance = 0x118;
        public const ulong RequiresLineOfSight = 0x127;
    }

    public static class RenderView
    {
        public const ulong LightingValid = 0x278;
        public const ulong SkyboxValid = 0x28D;
    }

    public static class Seat
    {
        public const ulong Occupant = 0x1E8;
    }

    public static class Sky
    {
        public const ulong MoonAngularSize = 0x1EC;
        public const ulong MoonTextureId = 0xB0;
        public const ulong SkyboxBk = 0xD8;
        public const ulong SkyboxDn = 0x100;
        public const ulong SkyboxFt = 0x128;
        public const ulong SkyboxLf = 0x150;
        public const ulong SkyboxOrientation = 0x1E0;
        public const ulong SkyboxRt = 0x178;
        public const ulong SkyboxUp = 0x1A0;
        public const ulong StarCount = 0x1F0;
        public const ulong SunAngularSize = 0x1F4;
        public const ulong SunTextureId = 0x1C8;
    }

    public static class SpecialMesh
    {
        public const ulong MeshId = 0xE0;
        public const ulong Offset = 0xA0;
        public const ulong Scale = 0xAC;
        public const ulong TextureId = 0x108;
    }

    public static class Team
    {
        public const ulong TeamColor = 0xA0;
    }

    public static class Terrain
    {
        public const ulong GrassLength = 0x208;
        public const ulong MaterialColors = 0x4D8;
        public const ulong WaterColor = 0x1F8;
        public const ulong WaterReflectance = 0x210;
        public const ulong WaterTransparency = 0x214;
        public const ulong WaterWaveSize = 0x218;
        public const ulong WaterWaveSpeed = 0x21C;
    }

    public static class Tool
    {
        public const ulong CanBeDropped = 0x440;
        public const ulong Enabled = 0x441;
        public const ulong Grip = 0x410;
        public const ulong GripForward = 0x428;
        public const ulong GripPos = 0x434;
        public const ulong GripRight = 0x410;
        public const ulong GripUp = 0x41C;
        public const ulong ManualActivationOnly = 0x442;
        public const ulong RequiresHandle = 0x443;
    }

    public static class Value
    {
        public const ulong Value = 0xA0;
    }

    public static class VehicleSeat
    {
        public const ulong MaxSpeed = 0x1F8;
        public const ulong Occupant = 0x1E0;
        public const ulong SteerFloat = 0x1FC;
        public const ulong ThrottleFloat = 0x200;
        public const ulong Torque = 0x204;
        public const ulong TurnSpeed = 0x208;
    }

    public static class VisualEngine
    {
        public const ulong Dimensions = 0xB40;
        public const ulong FakeDataModel = 0xB20;
        public const ulong Pointer = 0x7A872C0;
        public const ulong RenderView = 0xC80;
        public const ulong ViewMatrix = 0x1E0;
    }

    public static class Workspace
    {
        public const ulong CurrentCamera = 0x480;
        public const ulong ReadOnlyGravity = 0x9A8;
        public const ulong World = 0x3E8;
    }

    public static class World
    {
        public const ulong Gravity = 0x290;
        public const ulong Primitives = 0x2F8;
        public const ulong WorldSteps = 0x890;
    }

} // namespace RobloxOffsets
