#include "types.h"
#include "constants.h"
#include "intrinsics.h"
#include "natives.h"
#include "common.h"
#include "Vars.h"
#include "enums.h"
#include "DrawFunc.h"
#include "PS3.h"
#include "Functions.h"
#include "Background.h"
#include "VehicleSpawner.h"
void RequestControlOfid(Entity netid)
{
	int tick = 0;

	while (!NETWORK_HAS_CONTROL_OF_NETWORK_ID(netid) && tick <= 25)
	{
		NETWORK_REQUEST_CONTROL_OF_NETWORK_ID(netid);
		tick++;
	}
}
void TeleportMe(Ped ped, float x, float y, float z)
{
	Entity entityToTele = ped;
	if (IS_PED_SITTING_IN_ANY_VEHICLE(ped))
		entityToTele = GET_VEHICLE_PED_IS_USING(ped);
	RequestControlOfid(entityToTele);
	SET_ENTITY_COORDS(entityToTele, x, y, z, false, false, false, true);
	_ANIMATE_GAMEPLAY_CAM_ZOOM(0.0f, 250.0f);
	LOAD_ALL_OBJECTS_NOW();
}
void PlayAnimation(const char* animDict, const char* animName)
{
	REQUEST_ANIM_DICT(animDict);
	while (!HAS_ANIM_DICT_LOADED(animDict))
	{
		WAIT(0);
	}
	TASK_PLAY_ANIM(PLAYER_PED_ID(), animDict, animName, 8.0f, -8.0f, -1, 0, 0.0f, false, false, false);
	print("~g~Animation Played!", 3000);
}

void StopAnimation()
{
	CLEAR_PED_TASKS_IMMEDIATELY(PLAYER_PED_ID());
	print("~r~Animation Stopped!", 3000);
}
void TeleporttoNearestCar()
{
	int VehicleHandle = GET_CLOSEST_VEHICLE(GET_ENTITY_COORDS(PLAYER_PED_ID(), true), 100.0, 0, 71);
	SET_PED_INTO_VEHICLE(PLAYER_PED_ID(), VehicleHandle, -1);
}

void TeleportWaypoint()
{
	int WaypointHandle = GET_FIRST_BLIP_INFO_ID(8);
	if (DOES_BLIP_EXIST(WaypointHandle))
	{
		vector3 WaypointPos = GET_BLIP_COORDS(WaypointHandle);
		int Handle = PLAYER_PED_ID();
		if (IS_PED_IN_ANY_VEHICLE(Handle, 0))
			Handle = GET_VEHICLE_PED_IS_IN(PLAYER_PED_ID(), 0);
		SET_ENTITY_COORDS(Handle, WaypointPos.x, WaypointPos.y, WaypointPos.z + 5.0f, 0, 0, 0, 1);
		_ANIMATE_GAMEPLAY_CAM_ZOOM(0.0f, 250.0f);
		LOAD_ALL_OBJECTS_NOW();
	}
	else print("~r~dir point fl map!", 3000);
}
void GiveMeWeapons()
{
	uint Weapons[] = { 0x99B507EA, 0x678B81B1, 0x4E875F73, 0xAB564B93, 0x63AB0442, 0x958A4A8F, 0x440E4788, 0x84BD7BFD, 0x1B06D571, 0x5EF9FEC4, 0x22D8FE39, 0x99AEEB3B, 0x13532244, 0x2BE6766B, 0xEFE7E2DF, 0xBFEFFF6D, 0x83BF0278, 0xAF113F99, 0x9D07F764, 0x7FD62962, 0x1D073A89, 0x7846A318, 0xE284C527, 0x9D61E50F, 0x3656C8C1, 0x05FC3C11, 0x0C472FE2, 0x33058E22, 0xA284510B, 0x4DD2DC56, 0xB1CA77B1, 0x687652CE, 0x42BF8A85, 0x93E220BD, 0x2C3731D9, 0xFDBC8A50, 0x24B17070, 0x060EC506, 0x34A67B97, 0xFDBADCED, 0x23C9F95C, 0x497FACC3, 0xF9E6AA4B, 0x61012683, 0xC0A3098D, 0xD205520E, 0xBFD21232, 0x7F229F94, 0x92A27487, 0x083839C4, 0x7F7497E5, 0xA89CB99E, 0x3AABBBAA, 0xC734385A, 0x787F0BB, 0x47757124, 0xD04C944D };
	for (int i = 0; i < (sizeof(Weapons) / 4); i++)
		GIVE_DELAYED_WEAPON_TO_PED(PLAYER_PED_ID(), Weapons[i], 9999, 1);
	print("~b~All Weapons Received", 3000);
}

void GiveMecomponentWeapons()
{
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xAF113F99, 0x359B7AAE); //Advanced Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x0A3D4D34, 0x7BC4CDDC); //Combat PDW
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x13532244, 0x359B7AAE); //Micro SMG
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x22D8FE39, 0x359B7AAE); //AP Pistol
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xD205520E, 0x359B7AAE); //Heavy Pistol
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xC0A3098D, 0x7BC4CDDC); //Special Carbine
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x7F229F94, 0x7BC4CDDC); //Bullpump Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x1B06D571, 0x359B7AAE); //Pistol
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x5EF9FEC4, 0x359B7AAE); //Combat Pistol
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x99AEEB3B, 0x359B7AAE); //.50 Pistol
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x2BE6766B, 0x7BC4CDDC); //SMG
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xEFE7E2DF, 0x7BC4CDDC); //Assault SMG
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xBFEFFF6D, 0x7BC4CDDC); //Assault Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x83BF0278, 0x7BC4CDDC); //Carbine Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xAF113F99, 0x8EC1C979); //Extened Clip Advanced Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x05FC3C11, 0xBC54DA77); //Advanced scope Sniper Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x22D8FE39, 0x249A17D5); //Extended Clip AP Pistol
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x0C472FE2, 0xBC54DA77); //Advanced scope Heavy Sniper
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xD205520E, 0x64F9C62B); //Heavy Pistol
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xBFD21232, 0x7B0033B3); //SNS Pistol
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xC0A3098D, 0x7C8BD10E); //Special Carbine
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xE284C527, 0x86BD7F72); //Assault Shotgun
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x7F229F94, 0xB3688B0F); //Bullpump Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x7FD62962, 0xD6C59CD6); //Combat MG
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x1B06D571, 0xED265A1C); //Pistol
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x5EF9FEC4, 0xD67B4F2D); //Combat Pistol
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x99AEEB3B, 0xD9D3AC92); //.50 Pistol
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x083839C4, 0x33BA12E8); //Vintage Pistol
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x13532244, 0x10E6BA2B); //Micro SMG
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x2BE6766B, 0x350966FB); //SMG
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xEFE7E2DF, 0xBB46E417); //Assault SMG
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x0A3D4D34, 0x334A5203); //Combat PDW
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x9D07F764, 0x82158B47); //MG
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x61012683, 0xEAC8C270); //Gusenberg
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xBFEFFF6D, 0xB1214F9B); //Assault Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x83BF0278, 0x91109691); //Carbine Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xC734385A, 0xCCFD2AC5); //Marksman Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), GET_HASH_KEY("PICKUP_WEAPON_HEAVYSHOTGUN"), 0x971CF6FD); //Heavy Shotgun
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xAF113F99, 0xAA2C45B4); //Extened Clip Advanced Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x05FC3C11, 0xD2443DDC); //Advanced scope Sniper Rifle, 
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xC0A3098D, 0xA0D89C42); //Special Carbine
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x7F229F94, 0xAA2C45B4); //Bullpump Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x13532244, 0x9D2FBF29); //Micro SMG
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x2BE6766B, 0x3CC6BA57); //SMG
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xEFE7E2DF, 0x9D2FBF29); //Assault SMG
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x0A3D4D34, 0xAA2C45B4); //Combat PDW
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x3C00AFED, 0x82158B47); //MG
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xBFEFFF6D, 0x9D2FBF29); //Assault Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x83BF0278, 0xA0D89C42); //Carbine Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xAF113F99, 0x8EC1C979); //Advanced Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x05FC3C11, 0xA73D4664); //Sniper Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x22D8FE39, 0xC304849A); //AP Pistol
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xD205520E, 0xC304849A); //Heavy Pistol
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xC0A3098D, 0xA73D4664); //Special Carbine
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x7F229F94, 0x837445AA); //Bullpump Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x9D61E50F, 0xA73D4664); //Bullpump ShotGun
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x1B06D571, 0x65EA7EBB); //Pistol
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x5EF9FEC4, 0xC304849A); //Combat Pistol
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x99AEEB3B, 0xA73D4664); //.50 Pistol
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x083839C4, 0xC304849A); //Vintage Pistol
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x2BE6766B, 0xC304849A); //SMG
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xEFE7E2DF, 0xA73D4664); //Assault SMG
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xBFEFFF6D, 0xA73D4664); //Assault Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x83BF0278, 0x837445AA); //Carbine Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xC734385A, 0x837445AA); //Marksman Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x1D073A89, 0xE608B35E); //Pump Shotgun
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), GET_HASH_KEY("PICKUP_WEAPON_HEAVYSHOTGUN"), 0xA73D4664); //Heavy Shotgun
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xC0A3098D, 0xC164F53); //Special Carbine
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x7F229F94, 0xC164F53); //Bullpump Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x9D61E50F, 0xC164F53); //Bullpump ShotGun
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xBFEFFF6D, 0xC164F53); //Assault Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x83BF0278, 0xC164F53); //Carbine Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xC734385A, 0xC164F53); //Marksman Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x0A3D4D34, 0xC164F53); //Combat PDW
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x7FD62962, 0xC164F53); //Combat MG
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0xE284C527, 0xC164F53); //Assault Shotgun
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), GET_HASH_KEY("PICKUP_WEAPON_HEAVYSHOTGUN"), 0xC164F53); //Heavy Shotgun
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x83BF0278, 0xD89B9658); //Carbine Rifle
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x7FD62962, 0x492B257C); //Combat MG
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x7FD62962, 0x17DF42E9); //Combat MG
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x7FD62962, 0xC34EF234); //Combat MG
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x7FD62962, 0xB5E2575B); //Combat MG
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x7FD62962, 0xD6C59CD6); //Combat MG 
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x7FD62962, 0xA0D89C42);
	GIVE_WEAPON_COMPONENT_TO_PED(PLAYER_PED_ID(), 0x7FD62962, 0xE1FFB34A);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x1B06D571, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x5EF9FEC4, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x22D8FE39, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x99AEEB3B, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x13532244, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x2BE6766B, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0xEFE7E2DF, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0xBFEFFF6D, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x83BF0278, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0xAF113F99, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x9D07F764, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x7FD62962, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x1D073A89, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x7846A318, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0xE284C527, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x9D61E50F, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x05FC3C11, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x0C472FE2, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0xA284510B, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0xB1CA77B1, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x42BF8A85, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x687652CE, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x61012683, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0xC0A3098D, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0xD205520E, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0xBFD21232, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x7F229F94, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x083839C4, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x7F7497E5, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0xA89CB99E, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x63AB0442, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0xC734385A, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x0A3D4D34, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0xF9D04ADB, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), 0x0A3D4D34, 2);
	SET_PED_WEAPON_TINT_INDEX(PLAYER_PED_ID(), GET_HASH_KEY("PICKUP_WEAPON_HEAVYSHOTGUN"), 2);
	print("~b~All Weapons Components Received", 3000);
}


int simple_strcmp(const char* s1, const char* s2)
{
    while (*s1 && *s2)
    {
        if (*s1 != *s2) return 0;
        s1++;
        s2++;
    }
    return (*s1 == *s2); // يتحقق أنهما انتهيا في نفس الوقت
}

void ChangeMenu(int Menu)
{
	lastNumMenu[NumMenuLevel] = NumMenu;
	lastOption[NumMenuLevel] = currentOption;
	currentOption = 1;
	NumMenu = Menu;
	NumMenuLevel++;
}

int SR, SG, SB;

void AddTitle(char* Text)
{
	if(IS_GAME_AND_PLAYER_READY() == true)
	{
	DRAW_TEXT2(Text, TitleFont, (Title_X), (0.0840 + 0.0050), 0.9, 0.9, 0, 0, 0, 255, 0);
	DRAW_TEXT2(Text, TitleFont, (Title_X), (0.0840 - 0.0050), 0.9, 0.9, 0, 0, 0, 255, 0);
	DRAW_TEXT2(Text, TitleFont,  (Title_X + 0.0050), (0.0840), 0.9, 0.9, 0, 0, 0, 255, 0);
	DRAW_TEXT2(Text, TitleFont, (Title_X - 0.0050), (0.0840), 0.9, 0.9, 0, 0, 0, 255, 0);
	DRAW_TEXT2(Text, TitleFont, (Title_X), (0.0840), 0.9, 0.9, 240, 240, 240, 255, 0);
	}
	else if(NETWORK_IS_GAME_AND_PLAYER_READY() == true)
	{
	DRAW_TEXT2(Text, TitleFont, (Title_X), (0.0840 + 0.0050), 0.9, 0.9, 0, 0, 0, 255, 0);
	DRAW_TEXT2(Text, TitleFont, (Title_X), (0.0840 - 0.0050), 0.9, 0.9, 0, 0, 0, 255, 0);
	DRAW_TEXT2(Text, TitleFont,  (Title_X + 0.0050), (0.0840), 0.9, 0.9, 0, 0, 0, 255, 0);
	DRAW_TEXT2(Text, TitleFont, (Title_X - 0.0050), (0.0840), 0.9, 0.9, 0, 0, 0, 255, 0);
	DRAW_TEXT2(Text, TitleFont, (Title_X), (0.0840), 0.9, 0.9, 240, 240, 240, 255, 0);
	}
}
bool Maxhealth;
bool RemoveWeapons;
bool OffRadar;
bool NeverWanted;
bool verified = false;
bool isEnteringCode = false;
bool DeleteOldVehicle = true;  
bool Spawnincar = true;  
bool fPerson; 
void AddOption(char *option, char* spritedict, char* sprite, bool Normal, int color, char* Infox)
{
	optionCount++;
	if (currentOption == optionCount)
		InfoText = Infox;

	SelectedItem = false;
	SR = 255; SG = 255;  SB = 255;
	if (optionCount == currentOption)
	{
		SelectedItem = true;
		SR = 255; SG = 255;  SB = 255;
	}
	else
	SET_TEXT_OUTLINE();
if(IS_GAME_AND_PLAYER_READY() == true || NETWORK_IS_GAME_AND_PLAYER_READY() == true)
	{
	if(Normal == true)
	{
	if (currentOption <= maxOptions && optionCount <= maxOptions)
	{
		if(color == 1)
		{
		DRAW_RECT(Menu_X, (optionCount * 0.030f + 0.1410f), CenterDraw, 0.0285, BKG_R, BKG_G, BKG_B, 200);
		}
		if(color == 0)
		{
		DRAW_RECT(Menu_X, (optionCount * 0.030f + 0.1410f), CenterDraw, 0.0285, 0, 0, 0, 145);
		if(NumMenu == OnlinePlayers)
		DRAW_RECT(0.8250, (optionCount * 0.030f + 0.1410f), 0.0600, 0.0285, BKG_R, BKG_G, BKG_B, 180);
		}
		DRAW_TEXT_OPTION(option, OptionsFont, Cunt - 0.015 , (optionCount * 0.030f + 0.127f), 0.35000000, 0.35000000, false, 216, 18, 16, 255);
	}
	else if ((optionCount > (currentOption - maxOptions)) && optionCount <= currentOption)
	{
		if(color == 1)
		{
		DRAW_RECT(Menu_X, ((optionCount - (currentOption - maxOptions)) * 0.030f + 0.1410f), CenterDraw, 0.0285, BKG_R, BKG_G, BKG_B, 200);
		}
		if(color == 0)
		{
		DRAW_RECT(Menu_X,  ((optionCount - (currentOption - maxOptions)) * 0.030f + 0.1410f), CenterDraw, 0.0285, 0, 0, 0, 145);
		if(NumMenu == OnlinePlayers)
		DRAW_RECT(0.8250, ((optionCount - (currentOption - maxOptions)) * 0.030f + 0.1410f), 0.0600, 0.0285, BKG_R, BKG_G, BKG_B, 180);
		}
		DRAW_TEXT_OPTION(option, OptionsFont, Cunt - 0.015, ((optionCount - (currentOption - maxOptions)) * 0.030f + 0.127f), 0.35000000, 0.35000000, false, 216, 18, 16, 255);
	}
	
	}
	else
	{
	if (currentOption <= maxOptions && optionCount <= maxOptions)
	{
		if(color == 1)
		{
		DRAW_RECT(Menu_X, (optionCount * 0.030f + 0.1410f), CenterDraw, 0.0285, BKG_R, BKG_G, BKG_B, 200);
		}
		if(color == 0)
		{
		DRAW_RECT(Menu_X, (optionCount * 0.030f + 0.1410f), CenterDraw, 0.0285, 0, 0, 0, 145);
		if(NumMenu == OnlinePlayers)
		DRAW_RECT(0.8250, (optionCount * 0.030f + 0.1410f), 0.0600, 0.0285, BKG_R, BKG_G, BKG_B, 180);
		}
		
		SPRITE(spritedict, sprite, 0.6395, (optionCount * 0.030f + 0.1413f), 0.018, 0.028, 0, SR, SG, SB, 255);
		DRAW_TEXT_OPTION(option, OptionsFont, Cunt, (optionCount * 0.030f + 0.127f), 0.35000000, 0.35000000, false, 216, 18, 16, 255);
	}
	else if ((optionCount > (currentOption - maxOptions)) && optionCount <= currentOption)
	{
		if(color == 1)
		{
		DRAW_RECT(Menu_X, ((optionCount - (currentOption - maxOptions)) * 0.030f + 0.1410f), CenterDraw, 0.0285, BKG_R, BKG_G, BKG_B, 200); 
		}
		if(color == 0)
		{
		DRAW_RECT(Menu_X, ((optionCount - (currentOption - maxOptions)) * 0.030f + 0.1410f), CenterDraw, 0.0285, 0, 0, 0, 145);
		if(NumMenu == OnlinePlayers)
		DRAW_RECT(0.8250, ((optionCount - (currentOption - maxOptions)) * 0.030f + 0.1410f), 0.0600, 0.0285, BKG_R, BKG_G, BKG_B, 180);
		}
		DRAW_TEXT_OPTION(option, OptionsFont, Cunt, ((optionCount - (currentOption - maxOptions)) * 0.030f + 0.127f), 0.35000000, 0.35000000, false, 216, 18, 16, 255);
	}

	}
	}
}

void VehicleSpawner(char* name, Hash model)
{
	REQUEST_MODEL(model);
	while (!HAS_MODEL_LOADED(model)) WAIT(0);

	vector3 coords = GET_ENTITY_COORDS(PLAYER_PED_ID(), true);
	Vehicle veh = CREATE_VEHICLE(model, coords.x, coords.y, coords.z, 
	GET_ENTITY_HEADING(PLAYER_PED_ID()), true, false);
	SET_PED_INTO_VEHICLE(PLAYER_PED_ID(), veh, -1);
}



void addOption(char* option,  char* sprite, char* sprite2, int color, char* info)
{
	AddOption(option, sprite, sprite2, false, color, info);
}


void Toggle(char* Stat)
{

    //optionCount++;
	if (currentOption <= maxOptions && optionCount <= maxOptions)
		DRAW_TEXT(Stat, 0, CuntStat + 0.010, (optionCount * 0.030f + 0.127f), 0.36f, 0.36f, 255, 255, 255, 255, false,false, 0,0,0);
	else if ((optionCount > (currentOption - maxOptions)) && optionCount <= currentOption)
	{
		DRAW_TEXT(Stat, 0, CuntStat  + 0.010, (maxOptions * 0.030f + 0.127f), 0.36f, 0.36f, 255, 255, 255, 255, false,false, 0,0,0);
	}

}

float FixButtonsPos2 = 0.0040;
float SmallIcons = 0.0020;
float FixButtonsPos = 0.0100;
void CheckBox(char *option, bool BOOL, char *spritedict, char* sprite, int color, char* info)
{
	if (BOOL)
	{
		AddOption(option, spritedict, sprite, false, color, info);
		if(RandCheckBox == 0)
		{
		SPRITE("timerbars", "circle_checkpoints_big", 0.8700, (optionCount * 0.030f + 0.1413f), 0.0150 - SmallIcons, 0.0200 - SmallIcons, 0,  114, 204, 114, 200);//114	204	114
		}
		else if(RandCheckBox == 1)
		{
		Toggle("On");
		}
	}
	else
	{
		AddOption(option, spritedict, sprite, false, color, info);
		if(RandCheckBox == 0)
		{
		SPRITE("timerbars", "circle_checkpoints_big", 0.8700, (optionCount * 0.030f + 0.1413f), 0.0150 - SmallIcons, 0.0200 - SmallIcons, 0,  244, 50, 50, 200);//224	50	50
		}
		else if(RandCheckBox == 1)
		{
			Toggle("Off");
		}
	}
}
void AddScript(char *option, bool BOOL, char* button_1, char* button_2, char *spritedict, char* sprite, int color, char* info)
{
	if (BOOL)
	{
		AddOption(option, spritedict, sprite, false, color, info);
		if(RandCheckBox == 0)
		{
		SPRITE("timerbars", "circle_checkpoints_big", 0.8700, (optionCount * 0.030f + 0.1413f), 0.0150 - SmallIcons, 0.0200 - SmallIcons, 0,  114, 204, 114, 200);//114	204	114
		}
		else if(RandCheckBox == 1)
		{
		Toggle("On");
		}
	}
	else
	{
		AddOption(option, spritedict, sprite, false, color, info);
		if(RandCheckBox == 0)
		{
		SPRITE("timerbars", "circle_checkpoints_big", 0.8700, (optionCount * 0.030f + 0.1413f), 0.0150 - SmallIcons, 0.0200 - SmallIcons, 0,  244, 50, 50, 200);//224	50	50
		}
		else if(RandCheckBox == 1)
		{
			Toggle("Off");
		}
	}
	SPRITE("erootiik", button_1, 0.8240 - FixButtonsPos - FixButtonsPos2, (optionCount * 0.030f + 0.1413f), 0.015, 0.025, 0, 255, 255, 255, 255);
	if (optionCount == currentOption)
	{
	SPRITE("shared", "menuplus_32", 0.8360 - FixButtonsPos, (optionCount * 0.030f + 0.1413f), 0.019, 0.029, 0, 255, 255, 255, 255);
	}
	else 
	{
		SPRITE("shared", "menuplus_32", 0.8360 - FixButtonsPos, (optionCount * 0.030f + 0.1413f), 0.019, 0.029, 0, 255, 255, 255, 255);
	}
	SPRITE("erootiik", button_2, 0.8480 - FixButtonsPos + FixButtonsPos2, (optionCount * 0.030f + 0.1413f), 0.015, 0.025, 0, 255, 255, 255, 255);
}
void CheckBoxOld(char *option, bool BOOL, char *spritedict, char* sprite, int color, char* info)
{
	AddOption(option, spritedict, sprite, false, color, info);
	if (BOOL){
	if (currentOption <= maxOptions && optionCount <= maxOptions)
	{
		SPRITE("darts", "xj_v_blackboard01", 0.8700, (optionCount * 0.030f + 0.1413f), 0.0500, 0.0150, 0,  118, 118, 118, 255);//BACKGOURND BOOL
		SPRITE("darts", "xj_v_blackboard01", 0.8700 + 0.0120, (optionCount * 0.030f + 0.1413f),  0.0260, 0.0150, 0,  0, 255, 0, 255);//ON
	}
	else if ((optionCount > (currentOption - maxOptions)) && optionCount <= currentOption)
	{
		SPRITE("darts", "xj_v_blackboard01", 0.8700, (maxOptions * 0.030f + 0.1413f), 0.0500, 0.0150, 0,  118, 118, 118, 255);//BACKGOURND BOOL
		SPRITE("darts", "xj_v_blackboard01", 0.8700 + 0.0120, (maxOptions * 0.030f + 0.1413f),  0.0260, 0.0150, 0,  0, 255, 0, 255);//ON
	}
	}
	else
	{
		if (currentOption <= maxOptions && optionCount <= maxOptions)
	{
		SPRITE("darts", "xj_v_blackboard01", 0.8700, (optionCount * 0.030f + 0.1413f), 0.0500, 0.0150, 0,  118, 118, 118, 255);//BACKGOURND BOOL
		SPRITE("darts", "xj_v_blackboard01", 0.8700 - 0.0120, (optionCount * 0.030f + 0.1413f),  0.0260, 0.0150, 0,  255, 0, 0, 255);//ON
	}
	else if ((optionCount > (currentOption - maxOptions)) && optionCount <= currentOption)
	{
		SPRITE("darts", "xj_v_blackboard01", 0.8700, (maxOptions * 0.030f + 0.1413f), 0.0500, 0.0150, 0,  118, 118, 118, 255);//BACKGOURND BOOL
		SPRITE("darts", "xj_v_blackboard01", 0.8700 - 0.0120, (maxOptions * 0.030f + 0.1413f),  0.0260, 0.0150, 0,  255, 0, 0, 255);//ON
	}
	}
}


void FloatOption(char *option, float *var, float min, float max, float Default, char *spritedict, char* sprite, int color, char* info )
{
	AddOption(option, spritedict, sprite, false, color, info);
	if (currentOption <= maxOptions && optionCount <= maxOptions)
	{
	drawFloat(*var, true, 0.860, (optionCount  * 0.030f + 0.1250f), 0.36f, 0.36f, 255, 255, 255, 255);
	}
	else if ((optionCount > (currentOption - maxOptions)) && optionCount <= currentOption)
	{
		drawFloat(*var, true, 0.860, (maxOptions  * 0.030f + 0.1250f), 0.36f, 0.36f, 255, 255, 255, 255);
	}
 	if (currentOption == optionCount)
	{
				
				if (rightPress == true)
		{
			if (*var >= max)
			{
				*var = min;
			}
			else
			{
				*var = *var + 0.1000f;
			}
			rightPress = false;
		}
		else if (leftPress == true)
		{
			if (*var <= min)
			{
				*var = max;
			}
			else
			{
				*var = *var - 0.1000f;
			}
		leftPress = false;
		}
	}
}

char *status;
void addNetworkPlayer(char *option, int R, int G, int B, int player)
{
	optionCount++;
	SelectedItem4 = false;
	SR = 66; SG = 81;  SB = 121;
	if (optionCount == currentOption)
	{
		SelectedItem4 = true;
		SR = 66; SG = 81;  SB = 121;
	}

	if (currentOption <= maxOptions && optionCount <= maxOptions)
	{
		DRAW_RECT(Menu_X, (optionCount * 0.030f + 0.1410f), CenterDraw, 0.0285, BKG_R, BKG_G, BKG_B, 189);
	}
	else if ((optionCount > (currentOption - maxOptions)) && optionCount <= currentOption)
	{
		DRAW_RECT(Menu_X, ((optionCount - (currentOption - maxOptions)) * 0.030f + 0.1410f), CenterDraw, 0.0285, BKG_R, BKG_G, BKG_B, 189);
	}

	if (player == PLAYER_ID())
	{
		if (optionCount == currentOption)
		{
			SPRITE("mprankbadge", "globe", 0.6395, (player * 0.030f + 0.1710f), 0.021, 0.031, 0, 255, 174, 16, 255);
		}
		else
		{
			SPRITE("mprankbadge", "globe", 0.6395, (player * 0.030f + 0.1710f), 0.021, 0.031, 0, 255, 174, 16, 255);
		}
	}
	else
	{
		SPRITE("mprankbadge", "globe", 0.6395, (optionCount * 0.030f + 0.1413f), 0.021, 0.031, 0, SR, SG, SB, 255);
	}
	if (currentOption <= maxOptions && optionCount <= maxOptions)
	{
		if (NETWORK_PLAYER_HAS_HEADSET(player))
		{
			status = "leaderboard_audio_inactive";
			if (NETWORK_IS_PLAYER_MUTED_BY_ME(player))
				status = "leaderboard_audio_mute";
			else if (NETWORK_IS_PLAYER_TALKING(player))
				status = "leaderboard_audio_3";
			SPRITE("mpleaderboard", status, 0.8700, (optionCount * 0.030f + 0.1413f), 0.028, 0.038, 0, 255, 255, 255, 255);
		}
		else if (!NETWORK_PLAYER_HAS_HEADSET(player) && NETWORK_IS_PLAYER_MUTED_BY_ME(player))
		{
			SPRITE("mpleaderboard", "leaderboard_audio_mute", 0.8700, (optionCount * 0.030f + 0.1413f), 0.028, 0.038, 0, 255, 255, 255, 255);
		}
		DRAW_TEXT4(option, OptionsFont, Cunt, (optionCount * 0.030f + 0.127f), 0.35000000, 0.35000000, R, G, B, 255, false, false, 0, 0, 0);
	}
	else if ((optionCount > (currentOption - maxOptions)) && optionCount <= currentOption)
	{
		DRAW_TEXT4(option, OptionsFont, Cunt, ((optionCount - (currentOption - maxOptions)) * 0.030f + 0.127f), 0.35000000, 0.35000000, R, G, B, 255, false, false, 0, 0, 0);
		if (NETWORK_PLAYER_HAS_HEADSET(player))
		{
			status = "leaderboard_audio_inactive";
			if (NETWORK_IS_PLAYER_MUTED_BY_ME(player))
				status = "leaderboard_audio_mute";
			else if (NETWORK_IS_PLAYER_TALKING(player))
				status = "leaderboard_audio_3";
			SPRITE("mpleaderboard", status, 0.8700, (currentOption * 0.030f + 0.1413f), 0.028, 0.038, 0, 255, 255, 255, 255);
		}
		else if (!NETWORK_PLAYER_HAS_HEADSET(player) && NETWORK_IS_PLAYER_MUTED_BY_ME(player))
		{
			SPRITE("mpleaderboard", "leaderboard_audio_mute", 0.8700, (currentOption * 0.030f + 0.1413f), 0.028, 0.038, 0, 255, 255, 255, 255);
		}
	}
}


void FloatOptionFaster(char *option, float *var, float min, float max, float Default, char *spritedict, char* sprite, int color, char* info )
{
	AddOption(option, spritedict, sprite, false, color, info);
	if (currentOption <= maxOptions && optionCount <= maxOptions)
	{
	drawFloat(*var, true, 0.858, (optionCount  * 0.030f + 0.1250f), 0.36f, 0.36f, 255, 255, 255, 255);
	}
	else if ((optionCount > (currentOption - maxOptions)) && optionCount <= currentOption)
	{
		drawFloat(*var, true, 0.858, (maxOptions  * 0.030f + 0.1250f), 0.36f, 0.36f, 255, 255, 255, 255);
	}
 	if (currentOption == optionCount)
	{
				
				if (rightPress == true)
		{
			if (*var >= max)
			{
				*var = min;
			}
			else
			{
				*var = *var + 10.0000f;
			}
			rightPress = false;
		}
		else if (leftPress == true)
		{
			if (*var <= min)
			{
				*var = max;
			}
			else
			{
				*var = *var - 10.0000f;
			}
		leftPress = false;
		}
	}
}
typedef struct _NetworkPlayers
{
	char* gamertag;
	Ped ped;
	int id;
	bool connected;
} NetworkPlayers;

NetworkPlayers players[19];


void NetworkSystem()
{
	player_count = 0;
	for (int i = 0; i <= 18; i++)
	{
		Ped tmp_player_ped = GET_PLAYER_PED(i);
		players[player_count].ped = tmp_player_ped;
		players[player_count].gamertag = GET_PLAYER_NAME(i);
		players[player_count].id = i;
		players[player_count].connected = true;
		player_count++;
	}
}


int timerScrollSpeed;
bool fast;
bool check_button(int buttonID, bool checkSpeed)
{
	bool isPressed = false;
	if (IS_DISABLED_CONTROL_JUST_PRESSED(2, buttonID))
		return true;
	if (checkSpeed)
	{
		if(IS_DISABLED_CONTROL_PRESSED(2, buttonID))
		{
			timerScrollSpeed++;
			if (timerScrollSpeed > 7)
			{
				timerScrollSpeed = 6;
				fast = true;
				isPressed = true;
			}
		}
		if (IS_DISABLED_CONTROL_JUST_RELEASED(2, buttonID))
		{
			timerScrollSpeed = 0;
			fast = false;
		}
	}
	return isPressed;
}
bool delayed_key_press(int control)
{
	if (GET_GAME_TIMER() - lastButtonPress < buttonPressDelay)
	{
		return false;
	}

	if (IS_DISABLED_CONTROL_PRESSED(2, control) == true) 
	{
		lastButtonPress = GET_GAME_TIMER();
		return true;
	}
	return false;
}


int GET()
{
	if (PressX == true)
	{
		return currentOption;
		PressX = false;
	}
	else return 0;
}


void SetupTimer(int tickTime)
{
	if (newTimerTick) 
	{
		maxTimerCount = GET_GAME_TIMER() + tickTime;
		newTimerTick = false;
	}
}
bool IsTimerReady()
{
	return GET_GAME_TIMER() > maxTimerCount;
}
void ResetTimer()

{
	newTimerTick = true;
}
int Static_67  = 0;
float TimerGui = 0.0;
bool testT;
void SetupButtons()
{
	Static_67 = GET_FRAME_COUNT();
	if (!(GET_FRAME_COUNT() - Static_67 >= 2))
	{
		testT = true;
	}
	else testT = false;
	Static_67 = GET_FRAME_COUNT();
	//SetupTimer(20);
	if (NumMenu == Closed)
	{
		//if (IsTimerReady())
		//{//RS = R3 | LS = L3
		if (IS_DISABLED_CONTROL_PRESSED(2, INPUT_SCRIPT_PAD_RIGHT) && IS_DISABLED_CONTROL_PRESSED(2, INPUT_FRONTEND_ACCEPT) /* && SetGlobal(2394218 + 550 + 6, NULL, 1) != 0*/)
		{
			if (NETWORK_IS_GAME_AND_PLAYER_READY() == true || IS_GAME_AND_PLAYER_READY() == true)
			{
				SET_INPUT_EXCLUSIVE(2, INPUT_FRONTEND_Y);
				OpenMenuTimer++;
				if (OpenMenuTimer == 7)
				{
					if (EnableMusic)
					{
						TRIGGER_MUSIC_EVENT(SONG);
					}
					PLAY_SOUND_FRONTEND(-1, "YES", "HUD_FRONTEND_DEFAULT_SOUNDSET");
					NumMenu = Main_Menu;
					NumMenuLevel = 0;
					currentOption = 1;
					CreditText = " ";
					CreditTextTimer = 10;
					lastButtonPress = GET_GAME_TIMER();
					OpenMenuTimer = 0;
				}
			}
		}
		else if (!IS_DISABLED_CONTROL_PRESSED(2, INPUT_FRONTEND_ACCEPT) && !IS_DISABLED_CONTROL_PRESSED(2, INPUT_FRONTEND_RIGHT))
		{
			OpenMenuTimer = 0;
		}
		//ResetTimer();
	//}
	}
	else
	{
		if (testT == true)
		{
			//if (IsTimerReady())
			//{
			if (check_button(INPUT_FRONTEND_CANCEL, 0))
			{
				if (NumMenu == Main_Menu)
				{
					SET_PED_CAN_SWITCH_WEAPON(PLAYER_PED_ID(), true);
					if (EnableMusic)
					{
						TRIGGER_MUSIC_EVENT(SONG);
						TRIGGER_MUSIC_EVENT("GLOBAL_KILL_MUSIC");
					}
					PLAY_SOUND_FRONTEND(-1, "BACK", "HUD_FRONTEND_DEFAULT_SOUNDSET");
					NumMenu = Closed;
				}
				else
				{
					NumMenu = lastNumMenu[NumMenuLevel - 1];
					currentOption = lastOption[NumMenuLevel - 1];
					NumMenuLevel--;
					PLAY_SOUND_FRONTEND(-1, "BACK", "HUD_FRONTEND_DEFAULT_SOUNDSET");
				}
			}

			else if (check_button(INPUT_FRONTEND_ACCEPT, 0))
			{
				PLAY_SOUND_FRONTEND(-1, "SELECT", "HUD_FRONTEND_DEFAULT_SOUNDSET");
				PressX = true;
			}
			else if (check_button(INPUT_SCRIPT_PAD_UP, 1))
			{
				currentOption--;
				if (currentOption < 1)
				{
					currentOption = optionCount;
				}
				PLAY_SOUND_FRONTEND(-1, "NAV_UP_DOWN", "HUD_FRONTEND_DEFAULT_SOUNDSET");
			}
			else if (check_button(INPUT_SCRIPT_PAD_DOWN, 1))
			{
				currentOption++;
				if (currentOption > optionCount)
				{
					currentOption = 1;
				}
				PLAY_SOUND_FRONTEND(-1, "NAV_UP_DOWN", "HUD_FRONTEND_DEFAULT_SOUNDSET");
			}


			else if (check_button(INPUT_SCRIPT_PAD_RIGHT, 1))
			{
				rightPress = true;
				//PLAY_SOUND_FRONTEND(-1, "NAV_LEFT_RIGHT", "HUD_FRONTEND_DEFAULT_SOUNDSET");
			}
			else if (check_button(INPUT_SCRIPT_PAD_LEFT, 1))
			{
				leftPress = true;
				//PLAY_SOUND_FRONTEND(-1, "NAV_LEFT_RIGHT", "HUD_FRONTEND_DEFAULT_SOUNDSET");
			}
			//ResetTimer();
		//}
		}

	}
}

float conv360(float base, float min, float max) {
    // This is the function the script used. I just adapted it for C++.
    float fVar0;
    if (min == max) return min;
    fVar0 = max - min;
    base -= ROUND(base - min / fVar0) * fVar0;
    if (base < min) base += fVar0;
    return base;
}

void drawGlare(float pX, float pY, float sX , float sY, int r, int g, int b) {
    // Request the scaleform
    gGlareHandle = REQUEST_SCALEFORM_MOVIE("MP_MENU_GLARE");
    // Draw Scaleform
    DRAW_SCALEFORM_MOVIE(gGlareHandle, pX, pY, sX, sY, r, g, b, 255, 0); // Custom positioning & size
    // DRAW_SCALEFORM_MOVIE_FULLSCREEN(gGlareHandle, r, g, b, 255, 0); // Default positioning & size
}


int TimerGui2 = 0;
void SetupActions()
{
	 SET_PED_CAN_SWITCH_WEAPON(PLAYER_PED_ID(), false);
	if(IS_WARNING_MESSAGE_ACTIVE())
	{
		NumMenu = Closed;
	}
	DISABLE_CONTROL_ACTION(0, 19);
	DISABLE_CONTROL_ACTION(0, 20);
	DISABLE_CONTROL_ACTION(0, 21);
	DISABLE_CONTROL_ACTION(0, 27);
	DISABLE_CONTROL_ACTION(0, 54);
	DISABLE_CONTROL_ACTION(0, 123);
	DISABLE_CONTROL_ACTION(0, 124);
	DISABLE_CONTROL_ACTION(0, 125);
	DISABLE_CONTROL_ACTION(0, 126);
	DISABLE_CONTROL_ACTION(0, 138);
	DISABLE_CONTROL_ACTION(0, 139);
	DISABLE_CONTROL_ACTION(0, 140);
	DISABLE_CONTROL_ACTION(0, 177);
	DISABLE_CONTROL_ACTION(0, 178);
	DISABLE_CONTROL_ACTION(0, 179);
	DISABLE_CONTROL_ACTION(0, 207);
	SET_INPUT_EXCLUSIVE(2, 166);
	SET_INPUT_EXCLUSIVE(2, 167);
	SET_INPUT_EXCLUSIVE(2, 177);
	SET_INPUT_EXCLUSIVE(2, 178);
	SET_INPUT_EXCLUSIVE(2, 193);
	SET_INPUT_EXCLUSIVE(2, 194);
	SET_INPUT_EXCLUSIVE(2, 195);
	SET_INPUT_EXCLUSIVE(2, 202);
	SET_INPUT_EXCLUSIVE(2, 203);
	SET_INPUT_EXCLUSIVE(2, 204);
	SET_INPUT_EXCLUSIVE(2, 205);
	if(IS_PAUSE_MENU_ACTIVE())
	{
		NumMenu = Closed;
    }
	if(IS_WARNING_MESSAGE_ACTIVE())
	{
		NumMenu = Closed;
	}
	if(IS_GAME_AND_PLAYER_READY() == true)
	{
	if (optionCount > maxOptions)
	{
		DRAW_RECT(Menu_X - 0.1321, (((maxOptions * 0.030f) / 2) + 0.1332f), 0.0040, (maxOptions * 0.030f) + 0.1113, BannerR, BannerG, BannerB, 255);
		DRAW_RECT(Menu_X + 0.1322, (((maxOptions * 0.030f) / 2) + 0.1332f), 0.0040, (maxOptions * 0.030f) + 0.1113, BannerR, BannerG, BannerB, 255);
	}
	else
	{
		DRAW_RECT(Menu_X - 0.1321, (((optionCount * 0.030f) / 2) + 0.1332f), 0.0040, (optionCount * 0.030f) + 0.1113, BannerR, BannerG, BannerB, 255);
		DRAW_RECT(Menu_X + 0.1322, (((optionCount * 0.030f) / 2) + 0.1332f), 0.0040, (optionCount * 0.030f) + 0.1113, BannerR, BannerG, BannerB, 255);
	}
	DRAW_RECT(Menu_X, 0.1177f, CenterDraw, 0.080f,BannerR, BannerG, BannerB, 255);
	drawGlare(GlareX, GlareY, GlareXs, GlareYs, 115, 255, 255);
	BG();
		if (!IS_STRING_NULL_OR_EMPTY(InfoText))
		{
		if (optionCount > maxOptions)
		{
		DRAW_TEXT(InfoText, 0, 0.758 - 0.125, ((maxOptions + 2.2080) * 0.030f + 0.125f), 0.35f, 0.35f, 255, 255, 255, 255, false, false, 0, 0, 0);
		DRAW_RECT(Menu_X, (((maxOptions + 2.2080) * 0.030f) + 0.1415f), CenterDraw + 0.0080, 0.035f, BannerR, BannerG, BannerB, 255); //Info Box
		}
		else
		{
		DRAW_TEXT(InfoText, 0, 0.758- 0.125, ((optionCount + 2.2080) * 0.030f + 0.125f), 0.35f, 0.35f, 255, 255, 255, 255, false, false, 0, 0, 0);
		DRAW_RECT(Menu_X, (((optionCount + 2.2080) * 0.030f) + 0.1415f), CenterDraw + 0.0080, 0.035f, BannerR, BannerG, BannerB, 255); //Info Box
	    }
		}
		if (optionCount > maxOptions)
		{
		DRAW_TEXT("v2.0", 0, 0.758 - 0.125, ((maxOptions + 1) * 0.030f + 0.125f), 0.4f, 0.4f, 255, 255, 255, 255, false, false, 0, 0, 0);
		if(timerLoading != 0)
		{
		SPRITE("mpcarhud", "schyster", 0.6660, ((maxOptions + 2.2080) * 0.030f + 0.1055f), 0.018, 0.028, timerLoading, 255, 255, 255, 255);
		}
		draw_item_count(0.758 + 0.102, ((maxOptions + 1) * 0.030f + 0.125f), 0.4f, 0.4f);
		DRAW_RECT(Menu_X, (((maxOptions + 1) * 0.030f) + 0.1415f), CenterDraw, 0.035f, BannerR, BannerG, BannerB, 255); //Info Box
		}
		else
		{
			DRAW_TEXT("v2.0", 0, 0.758- 0.125, ((optionCount + 1) * 0.030f + 0.125f), 0.4f, 0.4f, 255, 255, 255, 255, false, false, 0, 0, 0);
			if(timerLoading != 0)
		{
		SPRITE("mpcarhud", "schyster", 0.6660, ((optionCount + 2.2080) * 0.030f + 0.1055f), 0.018, 0.028, timerLoading, 255, 255, 255, 255);
		}
		draw_item_count(0.758 + 0.102, ((optionCount + 1) * 0.030f + 0.125f), 0.4f, 0.4f);
		DRAW_RECT(Menu_X, (((optionCount + 1) * 0.030f) + 0.1415f), CenterDraw, 0.035f, BannerR, BannerG, BannerB, 255); //Info Box
	    }
	}
	else if(NETWORK_IS_GAME_AND_PLAYER_READY() == true)
	{
			DRAW_RECT(Menu_X, 0.1177f, CenterDraw, 0.080f,BannerR, BannerG, BannerB, 255);
	if (optionCount > maxOptions)
	{
		DRAW_RECT(Menu_X - 0.1321, (((maxOptions * 0.030f) / 2) + 0.1332f), 0.0040, (maxOptions * 0.030f) + 0.1113, BannerR, BannerG, BannerB, 255);
		DRAW_RECT(Menu_X + 0.1322, (((maxOptions * 0.030f) / 2) + 0.1332f), 0.0040, (maxOptions * 0.030f) + 0.1113, BannerR, BannerG, BannerB, 255);
	}
	else
	{
		DRAW_RECT(Menu_X - 0.1321, (((optionCount * 0.030f) / 2) + 0.1332f), 0.0040, (optionCount * 0.030f) + 0.1113, BannerR, BannerG, BannerB, 255);
		DRAW_RECT(Menu_X + 0.1322, (((optionCount * 0.030f) / 2) + 0.1332f), 0.0040, (optionCount * 0.030f) + 0.1113, BannerR, BannerG, BannerB, 255);
	}
	drawGlare(GlareX, GlareY, GlareXs, GlareYs, 115, 255, 255);
		if (!IS_STRING_NULL_OR_EMPTY(InfoText))
		{
		if (optionCount > maxOptions)
		{
		DRAW_TEXT(InfoText, 0, 0.758 - 0.125, ((maxOptions + 2.2080) * 0.030f + 0.125f), 0.35f, 0.35f, 255, 255, 255, 255, false, false, 0, 0, 0);
		DRAW_RECT(Menu_X, (((maxOptions + 2.2080) * 0.030f) + 0.1415f), CenterDraw + 0.0080, 0.035f, BannerR, BannerG, BannerB, 255); //Info Box
		}
		else
		{
		DRAW_TEXT(InfoText, 0, 0.758- 0.125, ((optionCount + 2.2080) * 0.030f + 0.125f), 0.35f, 0.35f, 255, 255, 255, 255, false, false, 0, 0, 0);
		DRAW_RECT(Menu_X, (((optionCount + 2.2080) * 0.030f) + 0.1415f), CenterDraw + 0.0080, 0.035f, BannerR, BannerG, BannerB, 255); //Info Box
	    }
		}
		if (optionCount > maxOptions)
		{
		DRAW_TEXT("v2.0", 0, 0.758 - 0.125, ((maxOptions + 1) * 0.030f + 0.125f), 0.4f, 0.4f, 255, 255, 255, 255, false, false, 0, 0, 0);
		if(timerLoading != 0)
		{
		SPRITE("mpcarhud", "schyster", 0.6630, ((maxOptions + 2.2080) * 0.030f + 0.1055f), 0.018, 0.028, timerLoading, 255, 255, 255, 255);
		}
		draw_item_count(0.758 + 0.102, ((maxOptions + 1) * 0.030f + 0.125f), 0.4f, 0.4f);
		DRAW_RECT(Menu_X, (((maxOptions + 1) * 0.030f) + 0.1415f), CenterDraw, 0.035f, BannerR, BannerG, BannerB, 255); //Info Box
		}
		else
		{
			DRAW_TEXT("v2.0", 0, 0.758- 0.125, ((optionCount + 1) * 0.030f + 0.125f), 0.4f, 0.4f, 255, 255, 255, 255, false, false, 0, 0, 0);
			if(timerLoading != 0)
		{
		SPRITE("mpcarhud", "schyster", 0.6630, ((optionCount + 2.2080) * 0.030f + 0.1055f), 0.018, 0.028, timerLoading, 255, 255, 255, 255);
		}
		draw_item_count(0.758 + 0.102, ((optionCount + 1) * 0.030f + 0.125f), 0.4f, 0.4f);
		DRAW_RECT(Menu_X, (((optionCount + 1) * 0.030f) + 0.1415f), CenterDraw, 0.035f, BannerR, BannerG, BannerB, 255); //Info Box
	    }
		if (optionCount > maxOptions)
		{
		SPRITE("commonmenu", "shop_arrows_upanddown", 0.758, ((maxOptions *  0.030f) + 0.1720f), 0.0320f, 0.0450f, 0, 255, 255, 255, 255);//draw up and down
		}
	}

}

void Setup_System()
{
	PressX = false;
	rightPress = false;
	leftPress = false;
}

void Loop()
{
	if (OffRadar)
	{
	_NETWORK_SET_ENTITY_VISIBLE_TO_NETWORK(PLAYER_PED_ID(), false);
	SET_PLAYER_VISIBLE_LOCALLY(PLAYER_ID(), false);
	SET_PLAYER_INVISIBLE_LOCALLY(PLAYER_ID(), true);
	print("~g~nta db ghost", 3000);
	}
}
	


void Menu(void)
{
	optionCount = 0;
	if (!verified)
	{
		AddTitle("Verification");
		addOption("ktb l code", "commonmenutu", "custom_mission", 1, "Use keyboard to unlock mod");

		if (GET() == 1 && !isEnteringCode)
		{
			isEnteringCode = true;
			DISPLAY_ONSCREEN_KEYBOARD(0, "FMMC_KEY_TIP8", "", "", "", "", "", 10);
		}

		if (UPDATE_ONSCREEN_KEYBOARD() == 1) // تم الإدخال
		{
			const char* input = GET_ONSCREEN_KEYBOARD_RESULT();
			if (simple_strcmp(input, "2001"))
			{
				print("~g~Access Granted!", 3000);
				verified = true;
			}
			else
			{
				print("~r~code ghalat", 3000);
			}
			isEnteringCode = false;
		}

		return; // لا نعرض باقي القوائم حتى يتم التحقق
	}
if (NumMenu == Main_Menu)
	{
		AddTitle("PS3 HUB MENU");
		addOption("players", "commonmenutu", "custom_mission", 1, "");
		addOption("Self options", "commonmenutu", "custom_mission", 1, "");
		addOption("Teleport Menu", "commonmenutu", "custom_mission", 1, "");
		addOption("Vehicle options", "commonmenutu", "custom_mission", 1, "");
		addOption("weapons", "commonmenutu", "custom_mission", 1, "");
		addOption("Animations", "commonmenutu", "custom_mission", 1, "");
		addOption("Credits", "commonmenutu", "custom_mission", 1, "");
		if (GET() == 1)
		{
			ChangeMenu(OnlinePlayers);
		}
		if (GET() == 2)
		{
			ChangeMenu(SubMenu1);
		}
		if (GET() == 3)
		{
			ChangeMenu(TeleportMenu);
		}
		if (GET() == 4)
		{
			ChangeMenu(VehicleMenu);
		}
		if (GET() == 5)
		{
			ChangeMenu(SubMenu4);
		}
		if (GET() == 6)
		{
			ChangeMenu(AnimationMenu);
		}
		if (GET() == 7)
		{
			ChangeMenu(Credits);
		}
	}
else if (NumMenu == SubMenu1)
	{
		AddTitle("self Options");
		addOption("Never Wanted", "commonmenutu", "custom_mission", 1, "");
		addOption("Max Health & Shield", "commonmenutu", "custom_mission", 1, "");
		CheckBox("off radar", OffRadar, "commonmenutu", "custom_mission", 0, "");
		
		if (GET() == 1) 
		{
			SET_MAX_WANTED_LEVEL(0);
			CLEAR_PLAYER_WANTED_LEVEL(PLAYER_ID());
			print("~g~Mchaw lpolice", 3000);
		}
		else if (GET() == 2)
		{
			SET_ENTITY_HEALTH(PLAYER_PED_ID(), 328);
			SET_PED_ARMOUR(PLAYER_PED_ID(), 100);
			print("~g~Health and Shield Maxed!", 3000);
		}
		else if (GET() == 3) 
		{
			OffRadar = !OffRadar;
		}
	}
else if (NumMenu == TeleportMenu)
	{
		AddTitle("TeleportMenu");
		addOption("محل صيانة السيارات", "commonmenutu", "custom_mission", 0, "");
		addOption("محل الاسلحة", "commonmenutu", "custom_mission", 1, "");
		addOption("محل الملابس", "commonmenutu", "custom_mission", 0, "");
		addOption("محل الوشم", "commonmenutu", "custom_mission", 1, "");
		addOption("محل حلاقة", "commonmenutu", "custom_mission", 0, "");
		addOption("محل الاقنعة", "commonmenutu", "custom_mission", 1, "");
		addOption("مطار", "commonmenutu", "custom_mission", 0, "");
		addOption("البحر", "commonmenutu", "custom_mission", 1, "");
		addOption("Mountain Chilliad", "commonmenutu", "custom_mission", 0, "");
		addOption("موقع هبوط هليكوبتر", "commonmenutu", "custom_mission", 1, "");
		addOption("مطار تريفر", "commonmenutu", "custom_mission", 1, "");
		addOption("مزرعة", "commonmenutu", "custom_mission", 0, "");
		addOption("على اقرب سيارة", "commonmenutu", "custom_mission", 1, "");
		addOption("Waypoint", "commonmenutu", "custom_mission", 0, "");
		if (GET() == 1)
		{
			TeleportMe(PLAYER_PED_ID(), -378.2f, -115.5f, 39.6f);

		}
		else if (GET() == 2)
		{
			TeleportMe(PLAYER_PED_ID(), 235.5f, -41.7f, 69.8f);
		}
		else if (GET() == 3)
		{
			TeleportMe(PLAYER_PED_ID(), 129.1f, -201.3f, 54.6f);
		}
		else if (GET() == 4)
		{
			TeleportMe(PLAYER_PED_ID(), 320.3f, 172.3f, 103.8f);
		}
		else if (GET() == 5)
		{
			TeleportMe(PLAYER_PED_ID(), -29.4f, -141.9f, 57.1f);
		}
		else if (GET() == 6)
		{
			TeleportMe(PLAYER_PED_ID(), -1341.7f, -1279.4f, 4.9f);
		}
		else if (GET() == 7)
		{
			TeleportMe(PLAYER_PED_ID(), -1084.0f, -2986.5f, 14.2f);
		}
		else if (GET() == 8)
		{
			TeleportMe(PLAYER_PED_ID(), -1465.1f, -1259.2f, 2.9f);
		}
		else if (GET() == 9)
		{
			TeleportMe(PLAYER_PED_ID(), 501.9f, 5594.1f, 795.7f);
		}
		else if (GET() == 10)
		{
			TeleportMe(PLAYER_PED_ID(), 128.4f, -617.7f, 206.2f);
		}
		else if (GET() == 11)
		{
			TeleportMe(PLAYER_PED_ID(), 2208.7f, 5578.2f, 53.8f);
		}
		else if (GET() == 12)
		{
			TeleportMe(PLAYER_PED_ID(), 3633.1f, 5006.4f, 12.8f);
		}
		else if (GET() == 13)
		{
			TeleporttoNearestCar();
		}
		else if (GET() == 14)
		{
			TeleportWaypoint();

		}
	}
else if (NumMenu == VehicleMenu)
{
	optionCount = 0;
	AddTitle("Vehicle Options");
	addOption("options", "commonmenutu", "custom_mission", 0, "");
	addOption("Super Cars", "commonmenutu", "custom_mission", 1, "");
	addOption("Sports Cars", "commonmenutu", "custom_mission", 1, "");
	addOption("SUVs", "commonmenutu", "custom_mission", 1, "");
	addOption("Coupes", "commonmenutu", "custom_mission", 1, "");
	addOption("Compacts", "commonmenutu", "custom_mission", 1, "");
	addOption("Sedans", "commonmenutu", "custom_mission", 1, "");
	addOption("Sports Classics", "commonmenutu", "custom_mission", 1, "");
	addOption("Muscle Cars", "commonmenutu", "custom_mission", 1, "");
	addOption("Vans", "commonmenutu", "custom_mission", 1, "");
	addOption("Off-Road", "commonmenutu", "custom_mission", 1, "");
	addOption("Commercial", "commonmenutu", "custom_mission", 1, "");
	addOption("Service", "commonmenutu", "custom_mission", 1, "");
	addOption("Utility", "commonmenutu", "custom_mission", 1, "");
	addOption("Industrial", "commonmenutu", "custom_mission", 1, "");
	addOption("Emergency", "commonmenutu", "custom_mission", 1, "");
	addOption("Military", "commonmenutu", "custom_mission", 1, "");
	addOption("Motorbikes", "commonmenutu", "custom_mission", 1, "");
	addOption("Bikes", "commonmenutu", "custom_mission", 1, "");
	addOption("Planes", "commonmenutu", "custom_mission", 1, "");
	addOption("Helicopters", "commonmenutu", "custom_mission", 1, "");
	addOption("Boats", "commonmenutu", "custom_mission", 1, "");
	if (GET() == 1) { NumMenu = VehicleOption; }
	 if (GET() == 2) { NumMenu = SuperCarsMenu; }
	 if (GET() == 3) { NumMenu = SportsCarsMenu; }
	 if (GET() == 4) { NumMenu = SUVsMenu; }
	 if (GET() == 5) { NumMenu = CoupesMenu; }
	 if (GET() == 6) { NumMenu = CompactsMenu; }
	 if (GET() == 7) { NumMenu = SedansMenu; }
	 if (GET() == 8) { NumMenu = SportsClassicsMenu; }
	 if (GET() == 9) { NumMenu = MuscleCarsMenu; }
	 if (GET() == 10) { NumMenu = VansMenu; }
	 if (GET() == 11) { NumMenu = OffRoadMenu; }
	 if (GET() == 12) { NumMenu = CommercialMenu; }
	 if (GET() == 13) { NumMenu = ServiceMenu; }
	 if (GET() == 14) { NumMenu = UtilityMenu; }
	 if (GET() == 15) { NumMenu = IndustrialMenu; }
	 if (GET() == 16) { NumMenu = EmergencyMenu; }
	 if (GET() == 17) { NumMenu = MilitaryMenu; }
	 if (GET() == 18) { NumMenu = MotorbikesMenu; }
	 if (GET() == 19) { NumMenu = BikesMenu; }
	 if (GET() == 20) { NumMenu = PlanesMenu; }
	 if (GET() == 21) { NumMenu = HelicoptersMenu; }
	 if (GET() == 22) { NumMenu = BoatsMenu; }
}
else if (NumMenu == VehicleOption) {
	VehicleOptions();
}
else if (NumMenu == SuperCarsMenu) {
	AddTitle("Super Cars");
	addOption("Adder", "commonmenutu", "custom_mission", 0, "");
	addOption("Bullet", "commonmenutu", "custom_mission", 0, "");
	addOption("Cheetah", "commonmenutu", "custom_mission", 0, "");
	addOption("Entity XF", "commonmenutu", "custom_mission", 0, "");
	addOption("Infurnus", "commonmenutu", "custom_mission", 0, "");
	addOption("Osiris", "commonmenutu", "custom_mission", 0, "");
	addOption("T20", "commonmenutu", "custom_mission", 0, "");
	addOption("Vacca", "commonmenutu", "custom_mission", 0, "");
	addOption("Voltic", "commonmenutu", "custom_mission", 0, "");
	addOption("Turismor", "commonmenutu", "custom_mission", 0, "");
	addOption("Zentorno", "commonmenutu", "custom_mission", 0, "");

	if (GET() == 1)
	{
		VehicleSpawner("Adder", VEHICLE_ADDER);
	}
	 if (GET() == 2)
	{
		VehicleSpawner("Bullet", VEHICLE_BULLET);
	}
	 if (GET() == 3)
	{
		VehicleSpawner("Cheetah", VEHICLE_CHEETAH);
	}
	 if (GET() == 4)
	{
		VehicleSpawner("Entity XF", VEHICLE_ENTITYXF);
	}
	 if (GET() == 5)
	{
		VehicleSpawner("Infurnus", VEHICLE_INFERNUS);
	}
	 if (GET() == 6)
	{
		VehicleSpawner("Osiris", VEHICLE_OSIRIS);
	}
	 if (GET() == 7)
	{
		VehicleSpawner("T20", VEHICLE_T20);
	}
	 if (GET() == 8)
	{
		VehicleSpawner("Vacca", VEHICLE_VACCA);
	}
	 if (GET() == 9)
	{
		VehicleSpawner("Voltic", VEHICLE_VOLTIC);
	}
	 if (GET() == 10)
	{
		VehicleSpawner("Turismor", VEHICLE_TURISMOR);
	}
	 if (GET() == 11)
	{
		VehicleSpawner("Zentorno", VEHICLE_ZENTORNO);
	}
}
else if (NumMenu == SportsCarsMenu) {
AddTitle("Sports Class");
addOption("Alpha", "commonmenutu", "custom_mission", 0, "");
addOption("Banshee", "commonmenutu", "custom_mission", 0, "");
addOption("Buffalo", "commonmenutu", "custom_mission", 0, "");
addOption("Carbonizzare", "commonmenutu", "custom_mission", 0, "");
addOption("Comet", "commonmenutu", "custom_mission", 0, "");
addOption("Coquette", "commonmenutu", "custom_mission", 0, "");
addOption("Elegy", "commonmenutu", "custom_mission", 0, "");
addOption("Feltzer", "commonmenutu", "custom_mission", 0, "");
addOption("Franklins Buffalo", "commonmenutu", "custom_mission", 0, "");
addOption("Furore", "commonmenutu", "custom_mission", 0, "");
addOption("Fusilade", "commonmenutu", "custom_mission", 0, "");
addOption("Futo", "commonmenutu", "custom_mission", 0, "");
addOption("Jester", "commonmenutu", "custom_mission", 0, "");
addOption("Jester - Liveary", "commonmenutu", "custom_mission", 0, "");
addOption("Khamelion", "commonmenutu", "custom_mission", 0, "");
addOption("Kuruma", "commonmenutu", "custom_mission", 0, "");
addOption("Kuruma - Armored", "commonmenutu", "custom_mission", 0, "");
addOption("Massacro", "commonmenutu", "custom_mission", 0, "");
addOption("Massacro - Liveary", "commonmenutu", "custom_mission", 0, "");
addOption("9F", "commonmenutu", "custom_mission", 0, "");
addOption("9F - Convertible", "commonmenutu", "custom_mission", 0, "");
addOption("Penumbra", "commonmenutu", "custom_mission", 0, "");
addOption("Rapid GT", "commonmenutu", "custom_mission", 0, "");
addOption("Rapid GT - Convetible", "commonmenutu", "custom_mission", 0, "");
addOption("Schwarzer", "commonmenutu", "custom_mission", 0, "");
addOption("Sultan", "commonmenutu", "custom_mission", 0, "");
addOption("Surano", "commonmenutu", "custom_mission", 0, "");

if (GET() == 1)
{
	VehicleSpawner("Alpha", VEHICLE_ALPHA);
}
 if (GET() == 2)
{
	VehicleSpawner("Banshee", VEHICLE_BANSHEE);
}
 if (GET() == 3)
{
	VehicleSpawner("Buffalo", VEHICLE_BUFFALO);
}
 if (GET() == 4)
{
	VehicleSpawner("Carbonizzare", VEHICLE_CARBONIZZARE);
}
 if (GET() == 5)
{
	VehicleSpawner("Comet", VEHICLE_COMET2);
}
 if (GET() == 6)
{
	VehicleSpawner("Coquette", VEHICLE_COQUETTE);
}
 if (GET() == 7)
{
	VehicleSpawner("Elegy", VEHICLE_ELEGY2);
}
 if (GET() == 8)
{
	VehicleSpawner("Feltzer", VEHICLE_FELTZER2);
}
 if (GET() == 9)
{
	VehicleSpawner("Franklins Buffalo", VEHICLE_BUFFALO2);
}
 if (GET() == 10)
{
	VehicleSpawner("Furore", VEHICLE_FUROREGT);
}
 if (GET() == 11)
{
	VehicleSpawner("Fusilade", VEHICLE_FUSILADE);
}
 if (GET() == 12)
{
	VehicleSpawner("Futo", VEHICLE_FUTO);
}
 if (GET() == 13)
{
	VehicleSpawner("Jester", VEHICLE_JESTER);
}
 if (GET() == 14)
{
	VehicleSpawner("Jester - Liveary", VEHICLE_JESTER2);
}
 if (GET() == 15)
{
	VehicleSpawner("Khamelion", VEHICLE_KHAMELION);
}
 if (GET() == 16)
{
	VehicleSpawner("Kuruma", VEHICLE_KURUMA);
}
 if (GET() == 17)
{
	VehicleSpawner("Kuruma - Armored", VEHICLE_KURUMA2);
}
 if (GET() == 18)
{
	VehicleSpawner("Massacro", VEHICLE_MASSACRO);
}
 if (GET() == 19)
{
	VehicleSpawner("Massacro - Liveary", VEHICLE_MASSACRO2);
}
 if (GET() == 20)
{
	VehicleSpawner("9F", VEHICLE_NINEF);
}
 if (GET() == 21)
{
	VehicleSpawner("9F - Convertible", VEHICLE_NINEF2);
}
 if (GET() == 22)
{
	VehicleSpawner("Penumbra", VEHICLE_PENUMBRA);
}
 if (GET() == 23)
{
	VehicleSpawner("Rapid GT", VEHICLE_RAPIDGT);
}
 if (GET() == 24)
{
	VehicleSpawner("Rapid GT - Convetible", VEHICLE_RAPIDGT2);
}
 if (GET() == 25)
{
	VehicleSpawner("Schwarzer", VEHICLE_SCHWARZER);
}
 if (GET() == 26)
{
	VehicleSpawner("Sultan", VEHICLE_SULTAN);
}
 if (GET() == 27)
{
	VehicleSpawner("Surano", VEHICLE_SURANO);
}
}
else if (NumMenu == SUVsMenu) {
	AddTitle("SUVs");
	addOption("Baller", "commonmenutu", "custom_mission", 0, "");
	addOption("Baller - Older", "commonmenutu", "custom_mission", 0, "");
	addOption("Beejay XL", "commonmenutu", "custom_mission", 0, "");
	addOption("Cavcade", "commonmenutu", "custom_mission", 0, "");
	addOption("Cavcade - Old", "commonmenutu", "custom_mission", 0, "");
	addOption("Gresley", "commonmenutu", "custom_mission", 0, "");
	addOption("Dubsta", "commonmenutu", "custom_mission", 0, "");
	addOption("Dubsta - Black", "commonmenutu", "custom_mission", 0, "");
	addOption("FQ 2", "commonmenutu", "custom_mission", 0, "");
	addOption("Granger", "commonmenutu", "custom_mission", 0, "");
	addOption("Habanero", "commonmenutu", "custom_mission", 0, "");
	addOption("Land Stalker", "commonmenutu", "custom_mission", 0, "");
	addOption("Mesa", "commonmenutu", "custom_mission", 0, "");
	addOption("Mesa - Snow", "commonmenutu", "custom_mission", 0, "");
	addOption("Patriot", "commonmenutu", "custom_mission", 0, "");
	addOption("Radius", "commonmenutu", "custom_mission", 0, "");
	addOption("Rocoto", "commonmenutu", "custom_mission", 0, "");
	addOption("Seminole", "commonmenutu", "custom_mission", 0, "");
	addOption("Serrano", "commonmenutu", "custom_mission", 0, "");
	addOption("Huntley S", "commonmenutu", "custom_mission", 0, "");

	if (GET() == 1) { VehicleSpawner("Baller", VEHICLE_BALLER2); }
	 if (GET() == 2) { VehicleSpawner("Baller - Older", VEHICLE_BALLER); }
	 if (GET() == 3) { VehicleSpawner("Beejay XL", VEHICLE_BJXL); }
	 if (GET() == 4) { VehicleSpawner("Cavcade", VEHICLE_CAVALCADE2); }
	 if (GET() == 5) { VehicleSpawner("Cavcade - Old", VEHICLE_CAVALCADE); }
	 if (GET() == 6) { VehicleSpawner("Gresley", VEHICLE_GRESLEY); }
	 if (GET() == 7) { VehicleSpawner("Dubsta", VEHICLE_DUBSTA); }
	 if (GET() == 8) { VehicleSpawner("Dubsta - Black", VEHICLE_DUBSTA2); }
	 if (GET() == 9) { VehicleSpawner("FQ 2", VEHICLE_FQ2); }
	 if (GET() == 10) { VehicleSpawner("Granger", VEHICLE_GRANGER); }
	 if (GET() == 11) { VehicleSpawner("Habanero", VEHICLE_HABANERO); }
	 if (GET() == 12) { VehicleSpawner("Land Stalker", VEHICLE_LANDSTALKER); }
	 if (GET() == 13) { VehicleSpawner("Mesa", VEHICLE_MESA); }
	 if (GET() == 14) { VehicleSpawner("Mesa - Snow", VEHICLE_MESA2); }
	 if (GET() == 15) { VehicleSpawner("Patriot", VEHICLE_PATRIOT); }
	 if (GET() == 16) { VehicleSpawner("Radius", VEHICLE_RADI); }
	 if (GET() == 17) { VehicleSpawner("Rocoto", VEHICLE_ROCOTO); }
	 if (GET() == 18) { VehicleSpawner("Seminole", VEHICLE_SEMINOLE); }
	 if (GET() == 19) { VehicleSpawner("Serrano", VEHICLE_SERRANO); }
	 if (GET() == 20) { VehicleSpawner("Huntley S", VEHICLE_HUNTLEY); }
}
else if (NumMenu == CoupesMenu) {
AddTitle("Coupes");
addOption("Cogcabrio", "commonmenutu", "custom_mission", 0, "");
addOption("Exemplar", "commonmenutu", "custom_mission", 0, "");
addOption("F620", "commonmenutu", "custom_mission", 0, "");
addOption("Felon", "commonmenutu", "custom_mission", 0, "");
addOption("Felon GT", "commonmenutu", "custom_mission", 0, "");
addOption("Jackal", "commonmenutu", "custom_mission", 0, "");
addOption("Oracle", "commonmenutu", "custom_mission", 0, "");
addOption("Oracle XS", "commonmenutu", "custom_mission", 0, "");
addOption("Sentinel", "commonmenutu", "custom_mission", 0, "");
addOption("Sentinel XS", "commonmenutu", "custom_mission", 0, "");
addOption("Windsor", "commonmenutu", "custom_mission", 0, "");
addOption("Zion", "commonmenutu", "custom_mission", 0, "");
addOption("Zion - Convertible", "commonmenutu", "custom_mission", 0, "");

if (GET() == 1) { VehicleSpawner("Cogcabrio", VEHICLE_COGCABRIO); }
 if (GET() == 2) { VehicleSpawner("Exemplar", VEHICLE_EXEMPLAR); }
 if (GET() == 3) { VehicleSpawner("F620", VEHICLE_F620); }
 if (GET() == 4) { VehicleSpawner("Felon", VEHICLE_FELON); }
 if (GET() == 5) { VehicleSpawner("Felon GT", VEHICLE_FELON2); }
 if (GET() == 6) { VehicleSpawner("Jackal", VEHICLE_JACKAL); }
 if (GET() == 7) { VehicleSpawner("Oracle", VEHICLE_ORACLE); }
 if (GET() == 8) { VehicleSpawner("Oracle XS", VEHICLE_ORACLE2); }
 if (GET() == 9) { VehicleSpawner("Sentinel", VEHICLE_SENTINEL2); }
 if (GET() == 10) { VehicleSpawner("Sentinel XS", VEHICLE_SENTINEL); }
 if (GET() == 11) { VehicleSpawner("Windsor", VEHICLE_WINDSOR); }
 if (GET() == 12) { VehicleSpawner("Zion", VEHICLE_ZION); }
 if (GET() == 13) { VehicleSpawner("Zion - Convertible", VEHICLE_ZION2); }
}
else if (NumMenu == CompactsMenu)
{
AddTitle("Compacts");
addOption("Blista", "commonmenutu", "custom_mission", 0, "");
addOption("Dilettan", "commonmenutu", "custom_mission", 0, "");
addOption("Dilettan - Patrol", "commonmenutu", "custom_mission", 0, "");
addOption("Issi", "commonmenutu", "custom_mission", 0, "");
addOption("Panto", "commonmenutu", "custom_mission", 0, "");
addOption("Prairie", "commonmenutu", "custom_mission", 0, "");
addOption("Rhapsody", "commonmenutu", "custom_mission", 0, "");

if (GET() == 1) { VehicleSpawner("Blista", VEHICLE_BLISTA); }
 if (GET() == 2) { VehicleSpawner("Dilettan", VEHICLE_DILETTANTE); }
 if (GET() == 3) { VehicleSpawner("Dilettan - Patrol", VEHICLE_DILETTANTE2); }
 if (GET() == 4) { VehicleSpawner("Issi", VEHICLE_ISSI2); }
 if (GET() == 5) { VehicleSpawner("Panto", VEHICLE_PANTO); }
 if (GET() == 6) { VehicleSpawner("Prairie", VEHICLE_PRAIRIE); }
 if (GET() == 7) { VehicleSpawner("Rhapsody", VEHICLE_RHAPSODY); }
}
else if (NumMenu == SedansMenu)
 {
AddTitle("Sedans");
addOption("Asea", "commonmenutu", "custom_mission", 0, "");
addOption("Asea - Snow", "commonmenutu", "custom_mission", 0, "");
addOption("Asterope", "commonmenutu", "custom_mission", 0, "");
addOption("Emperor", "commonmenutu", "custom_mission", 0, "");
addOption("Emperor - Rusty", "commonmenutu", "custom_mission", 0, "");
addOption("Emperor - Snow", "commonmenutu", "custom_mission", 0, "");
addOption("Fugitive", "commonmenutu", "custom_mission", 0, "");
addOption("Glendale", "commonmenutu", "custom_mission", 0, "");
addOption("Ingot", "commonmenutu", "custom_mission", 0, "");
addOption("Intruder", "commonmenutu", "custom_mission", 0, "");
addOption("Premier", "commonmenutu", "custom_mission", 0, "");
addOption("Primo", "commonmenutu", "custom_mission", 0, "");
addOption("Reigna", "commonmenutu", "custom_mission", 0, "");
addOption("Romero", "commonmenutu", "custom_mission", 0, "");
addOption("Schafter", "commonmenutu", "custom_mission", 0, "");
addOption("Stainer", "commonmenutu", "custom_mission", 0, "");
addOption("Stratum", "commonmenutu", "custom_mission", 0, "");
addOption("Stretch Limo", "commonmenutu", "custom_mission", 0, "");
addOption("Super Diamond", "commonmenutu", "custom_mission", 0, "");
addOption("Surge", "commonmenutu", "custom_mission", 0, "");
addOption("Tailgater", "commonmenutu", "custom_mission", 0, "");
addOption("Warrener", "commonmenutu", "custom_mission", 0, "");
addOption("Washington", "commonmenutu", "custom_mission", 0, "");

if (GET() == 1) { VehicleSpawner("Asea", VEHICLE_ASEA); }
 if (GET() == 2) { VehicleSpawner("Asea - Snow", VEHICLE_ASEA2); }
 if (GET() == 3) { VehicleSpawner("Asterope", VEHICLE_ASTEROPE); }
 if (GET() == 4) { VehicleSpawner("Emperor", VEHICLE_EMPEROR); }
 if (GET() == 5) { VehicleSpawner("Emperor - Rusty", VEHICLE_EMPEROR2); }
 if (GET() == 6) { VehicleSpawner("Emperor - Snow", VEHICLE_EMPEROR3); }
 if (GET() == 7) { VehicleSpawner("Fugitive", VEHICLE_FUGITIVE); }
 if (GET() == 8) { VehicleSpawner("Glendale", VEHICLE_GLENDALE); }
 if (GET() == 9) { VehicleSpawner("Ingot", VEHICLE_INGOT); }
 if (GET() == 10) { VehicleSpawner("Intruder", VEHICLE_INTRUDER); }
 if (GET() == 11) { VehicleSpawner("Premier", VEHICLE_PREMIER); }
 if (GET() == 12) { VehicleSpawner("Primo", VEHICLE_PRIMO); }
 if (GET() == 13) { VehicleSpawner("Reigna", VEHICLE_REGINA); }
 if (GET() == 14) { VehicleSpawner("Romero", VEHICLE_ROMERO); }
 if (GET() == 15) { VehicleSpawner("Schafter", VEHICLE_SCHAFTER2); }
 if (GET() == 16) { VehicleSpawner("Stainer", VEHICLE_STANIER); }
 if (GET() == 17) { VehicleSpawner("Stratum", VEHICLE_STRATUM); }
 if (GET() == 18) { VehicleSpawner("Stretch Limo", VEHICLE_STRETCH); }
 if (GET() == 19) { VehicleSpawner("Super Diamond", VEHICLE_SUPERD); }
 if (GET() == 20) { VehicleSpawner("Surge", VEHICLE_SURGE); }
 if (GET() == 21) { VehicleSpawner("Tailgater", VEHICLE_TAILGATER); }
 if (GET() == 22) { VehicleSpawner("Warrener", VEHICLE_WARRENER); }
 if (GET() == 23) { VehicleSpawner("Washington", VEHICLE_WASHINGTON); }
}
else if (NumMenu == SportsClassicsMenu) 
{
AddTitle("Sports Classics");
addOption("JB700", "commonmenutu", "custom_mission", 0, "");
addOption("Manana", "commonmenutu", "custom_mission", 0, "");
addOption("Monroe", "commonmenutu", "custom_mission", 0, "");
addOption("Stinger", "commonmenutu", "custom_mission", 0, "");
addOption("Stinger - Convertible", "commonmenutu", "custom_mission", 0, "");
addOption("Tornado", "commonmenutu", "custom_mission", 0, "");
addOption("Tornado - Convertible", "commonmenutu", "custom_mission", 0, "");
addOption("Tornado - Rusty", "commonmenutu", "custom_mission", 0, "");
addOption("Tornado - Easter Egg", "commonmenutu", "custom_mission", 0, "");
addOption("Z Type", "commonmenutu", "custom_mission", 0, "");
addOption("Roosevelt", "commonmenutu", "custom_mission", 0, "");
addOption("Pigalle", "commonmenutu", "custom_mission", 0, "");
addOption("Coquette2", "commonmenutu", "custom_mission", 0, "");
addOption("Coquette3", "commonmenutu", "custom_mission", 0, "");
addOption("Casco", "commonmenutu", "custom_mission", 0, "");
addOption("Sterling GT", "commonmenutu", "custom_mission", 0, "");

if (GET() == 1) { VehicleSpawner("JB700", VEHICLE_JB700); }
 if (GET() == 2) { VehicleSpawner("Manana", VEHICLE_MANANA); }
 if (GET() == 3) { VehicleSpawner("Monroe", VEHICLE_MONROE); }
 if (GET() == 4) { VehicleSpawner("Stinger", VEHICLE_STINGERGT); }
 if (GET() == 5) { VehicleSpawner("Stinger - Convertible", VEHICLE_STINGER); }
 if (GET() == 6) { VehicleSpawner("Tornado", VEHICLE_TORNADO); }
 if (GET() == 7) { VehicleSpawner("Tornado - Convertible", VEHICLE_TORNADO2); }
 if (GET() == 8) { VehicleSpawner("Tornado - Rusty", VEHICLE_TORNADO3); }
 if (GET() == 9) { VehicleSpawner("Tornado - Easter Egg", VEHICLE_TORNADO4); }
 if (GET() == 10) { VehicleSpawner("Z Type", VEHICLE_ZTYPE); }
 if (GET() == 11) { VehicleSpawner("Roosevelt", VEHICLE_BTYPE); }
 if (GET() == 12) { VehicleSpawner("Pigalle", VEHICLE_PIGALLE); }
 if (GET() == 13) { VehicleSpawner("Coquette2", VEHICLE_COQUETTE2); }
 if (GET() == 14) { VehicleSpawner("Coquette3", VEHICLE_COQUETTE3); }
 if (GET() == 15) { VehicleSpawner("Casco", VEHICLE_CASCO); }
 if (GET() == 16) { VehicleSpawner("Sterling GT", VEHICLE_FELTZER3); }
}
else if (NumMenu == MuscleCarsMenu) 
{
AddTitle("Muscle");
addOption("Buccaneer", "commonmenutu", "custom_mission", 0, "");
addOption("Hot Knife", "commonmenutu", "custom_mission", 0, "");
addOption("Dominator", "commonmenutu", "custom_mission", 0, "");
addOption("Gauntlet", "commonmenutu", "custom_mission", 0, "");
addOption("Phoenix", "commonmenutu", "custom_mission", 0, "");
addOption("Picador", "commonmenutu", "custom_mission", 0, "");
addOption("Rat Loader", "commonmenutu", "custom_mission", 0, "");
addOption("Ruiner", "commonmenutu", "custom_mission", 0, "");
addOption("Sabre Turbo", "commonmenutu", "custom_mission", 0, "");
addOption("Voodoo", "commonmenutu", "custom_mission", 0, "");
addOption("Vigero", "commonmenutu", "custom_mission", 0, "");
addOption("Blade", "commonmenutu", "custom_mission", 0, "");
addOption("Rat Truck", "commonmenutu", "custom_mission", 0, "");
addOption("Slam Ute", "commonmenutu", "custom_mission", 0, "");
addOption("Slam Van", "commonmenutu", "custom_mission", 0, "");
addOption("Virgo", "commonmenutu", "custom_mission", 0, "");
addOption("Chino", "commonmenutu", "custom_mission", 0, "");

if (GET() == 1) { VehicleSpawner("Buccaneer", VEHICLE_BUCCANEER); }
 if (GET() == 2) { VehicleSpawner("Hot Knife", VEHICLE_HOTKNIFE); }
 if (GET() == 3) { VehicleSpawner("Dominator", VEHICLE_DOMINATOR); }
 if (GET() == 4) { VehicleSpawner("Gauntlet", VEHICLE_GAUNTLET); }
 if (GET() == 5) { VehicleSpawner("Phoenix", VEHICLE_PHOENIX); }
 if (GET() == 6) { VehicleSpawner("Picador", VEHICLE_PICADOR); }
 if (GET() == 7) { VehicleSpawner("Rat Loader", VEHICLE_RATLOADER); }
 if (GET() == 8) { VehicleSpawner("Ruiner", VEHICLE_RUINER); }
 if (GET() == 9) { VehicleSpawner("Sabre Turbo", VEHICLE_SABREGT); }
 if (GET() == 10) { VehicleSpawner("Voodoo", VEHICLE_VOODOO2); }
 if (GET() == 11) { VehicleSpawner("Vigero", VEHICLE_VIGERO); }
 if (GET() == 12) { VehicleSpawner("Blade", VEHICLE_BLADE); }
 if (GET() == 13) { VehicleSpawner("Rat Truck", VEHICLE_RATLOADER2); }
 if (GET() == 14) { VehicleSpawner("Slam Ute", VEHICLE_SLAMVAN); }
 if (GET() == 15) { VehicleSpawner("Slam Van", VEHICLE_SLAMVAN); }
 if (GET() == 16) { VehicleSpawner("Virgo", VEHICLE_VIRGO); }
 if (GET() == 17) { VehicleSpawner("Chino", VEHICLE_CHINO); }
}
else if (NumMenu == VansMenu) 
{
AddTitle("Vans");
addOption("Bison", "commonmenutu", "custom_mission", 0, "");
addOption("Bison - Construction", "commonmenutu", "custom_mission", 0, "");
addOption("Bison - Landscaping", "commonmenutu", "custom_mission", 0, "");
addOption("Boxville - Water & Power", "commonmenutu", "custom_mission", 0, "");
addOption("Boxville - Postal", "commonmenutu", "custom_mission", 0, "");
addOption("Boxville - Humane Labs", "commonmenutu", "custom_mission", 0, "");
addOption("Boxville - Post OP", "commonmenutu", "custom_mission", 0, "");
addOption("Bobcat XL", "commonmenutu", "custom_mission", 0, "");
addOption("Burrito", "commonmenutu", "custom_mission", 0, "");
addOption("Burrito - Construction", "commonmenutu", "custom_mission", 0, "");
addOption("Burrito - Bugstars", "commonmenutu", "custom_mission", 0, "");
addOption("Burrito - Snowy", "commonmenutu", "custom_mission", 0, "");
addOption("Burrito - The Lost MC", "commonmenutu", "custom_mission", 0, "");
addOption("Burrito - Gang", "commonmenutu", "custom_mission", 0, "");
addOption("Camper", "commonmenutu", "custom_mission", 0, "");
addOption("Journey", "commonmenutu", "custom_mission", 0, "");
addOption("Minivan", "commonmenutu", "custom_mission", 0, "");
addOption("Pony", "commonmenutu", "custom_mission", 0, "");
addOption("Pony - Weed", "commonmenutu", "custom_mission", 0, "");
addOption("Rumpo - Weazel News", "commonmenutu", "custom_mission", 0, "");
addOption("Rumpo - Deludamol", "commonmenutu", "custom_mission", 0, "");
addOption("Speedo", "commonmenutu", "custom_mission", 0, "");
addOption("Clown Van", "commonmenutu", "custom_mission", 0, "");
addOption("Surfer", "commonmenutu", "custom_mission", 0, "");
addOption("Surfer - Rusty", "commonmenutu", "custom_mission", 0, "");
addOption("Taco", "commonmenutu", "custom_mission", 0, "");
addOption("YOUGA", "commonmenutu", "custom_mission", 0, "");
addOption("Paradise", "commonmenutu", "custom_mission", 0, "");

if (GET() == 1) { VehicleSpawner("Bison", VEHICLE_BISON); }
 if (GET() == 2) { VehicleSpawner("Bison - Construction", VEHICLE_BISON2); }
 if (GET() == 3) { VehicleSpawner("Bison - Landscaping", VEHICLE_BISON3); }
 if (GET() == 4) { VehicleSpawner("Boxville - Water & Power", VEHICLE_BOXVILLE); }
 if (GET() == 5) { VehicleSpawner("Boxville - Postal", VEHICLE_BOXVILLE2); }
 if (GET() == 6) { VehicleSpawner("Boxville - Humane Labs", VEHICLE_BOXVILLE3); }
 if (GET() == 7) { VehicleSpawner("Boxville - Post OP", VEHICLE_BOXVILLE4); }
 if (GET() == 8) { VehicleSpawner("Bobcat XL", VEHICLE_BOBCATXL); }
 if (GET() == 9) { VehicleSpawner("Burrito", VEHICLE_BURRITO3); }
 if (GET() == 10) { VehicleSpawner("Burrito - Construction", VEHICLE_BURRITO); }
 if (GET() == 11) { VehicleSpawner("Burrito - Bugstars", VEHICLE_BURRITO2); }
 if (GET() == 12) { VehicleSpawner("Burrito - Snowy", VEHICLE_BURRITO5); }
 if (GET() == 13) { VehicleSpawner("Burrito - The Lost MC", VEHICLE_GBURRITO); }
 if (GET() == 14) { VehicleSpawner("Burrito - Gang", VEHICLE_GBURRITO2); }
 if (GET() == 15) { VehicleSpawner("Camper", VEHICLE_CAMPER); }
 if (GET() == 16) { VehicleSpawner("Journey", VEHICLE_JOURNEY); }
 if (GET() == 17) { VehicleSpawner("Minivan", VEHICLE_MINIVAN); }
 if (GET() == 18) { VehicleSpawner("Pony", VEHICLE_PONY); }
 if (GET() == 19) { VehicleSpawner("Pony - Weed", VEHICLE_PONY2); }
 if (GET() == 20) { VehicleSpawner("Rumpo - Weazel News", VEHICLE_RUMPO); }
 if (GET() == 21) { VehicleSpawner("Rumpo - Deludamol", VEHICLE_RUMPO2); }
 if (GET() == 22) { VehicleSpawner("Speedo", VEHICLE_SPEEDO); }
 if (GET() == 23) { VehicleSpawner("Clown Van", VEHICLE_SPEEDO2); }
 if (GET() == 24) { VehicleSpawner("Surfer", VEHICLE_SURFER); }
 if (GET() == 25) { VehicleSpawner("Surfer - Rusty", VEHICLE_SURFER2); }
 if (GET() == 26) { VehicleSpawner("Taco", VEHICLE_TACO); }
 if (GET() == 27) { VehicleSpawner("YOUGA", VEHICLE_YOUGA); }
 if (GET() == 28) { VehicleSpawner("Paradise", VEHICLE_PARADISE); }
}
else if (NumMenu == OffRoadMenu) 
{
AddTitle("Off-Road");
addOption("Injection", "commonmenutu", "custom_mission", 0, "");
addOption("Blazer", "commonmenutu", "custom_mission", 0, "");
addOption("Blazer - Life Guard", "commonmenutu", "custom_mission", 0, "");
addOption("Blazer - HotRod", "commonmenutu", "custom_mission", 0, "");
addOption("Trevor's Truck", "commonmenutu", "custom_mission", 0, "");
addOption("Dune Buggy", "commonmenutu", "custom_mission", 0, "");
addOption("Alien Car", "commonmenutu", "custom_mission", 0, "");
addOption("Dune Loader", "commonmenutu", "custom_mission", 0, "");
addOption("Mesa - Merryweather", "commonmenutu", "custom_mission", 0, "");
addOption("Rancher XL", "commonmenutu", "custom_mission", 0, "");
addOption("Rancher XL - Snowy", "commonmenutu", "custom_mission", 0, "");
addOption("Rebel", "commonmenutu", "custom_mission", 0, "");
addOption("Rebel - Rusty", "commonmenutu", "custom_mission", 0, "");
addOption("Sandking XL", "commonmenutu", "custom_mission", 0, "");
addOption("Sandking SWB", "commonmenutu", "custom_mission", 0, "");
addOption("Bifta - Buggy", "commonmenutu", "custom_mission", 0, "");
addOption("Kalahari", "commonmenutu", "custom_mission", 0, "");
addOption("Dubsta 6x6", "commonmenutu", "custom_mission", 0, "");
addOption("Monster Truck", "commonmenutu", "custom_mission", 0, "");
addOption("Insurgent", "commonmenutu", "custom_mission", 0, "");
addOption("Insurgent - Pick Up", "commonmenutu", "custom_mission", 0, "");
addOption("Ute With Gun", "commonmenutu", "custom_mission", 0, "");
addOption("Brawler", "commonmenutu", "custom_mission", 0, "");

if (GET() == 1) { VehicleSpawner("Injection", VEHICLE_BFINJECTION); }
 if (GET() == 2) { VehicleSpawner("Blazer", VEHICLE_BLAZER); }
 if (GET() == 3) { VehicleSpawner("Blazer - Life Guard", VEHICLE_BLAZER2); }
 if (GET() == 4) { VehicleSpawner("Blazer - HotRod", VEHICLE_BLAZER2); }
 if (GET() == 5) { VehicleSpawner("Trevor's Truck", VEHICLE_BODHI2); }
 if (GET() == 6) { VehicleSpawner("Dune Buggy", VEHICLE_DUNE); }
 if (GET() == 7) { VehicleSpawner("Alien Car", VEHICLE_DUNE2); }
 if (GET() == 8) { VehicleSpawner("Dune Loader", VEHICLE_DLOADER); }
 if (GET() == 9) { VehicleSpawner("Mesa - Merryweather", VEHICLE_MESA3); }
 if (GET() == 10) { VehicleSpawner("Rancher XL", VEHICLE_RANCHERXL); }
 if (GET() == 11) { VehicleSpawner("Rancher XL - Snowy", VEHICLE_RANCHERXL2); }
 if (GET() == 12) { VehicleSpawner("Rebel", VEHICLE_REBEL2); }
 if (GET() == 13) { VehicleSpawner("Rebel - Rusty", VEHICLE_REBEL); }
 if (GET() == 14) { VehicleSpawner("Sandking XL", VEHICLE_SANDKING); }
 if (GET() == 15) { VehicleSpawner("Sandking SWB", VEHICLE_SANDKING2); }
 if (GET() == 16) { VehicleSpawner("Bifta - Buggy", VEHICLE_BIFTA); }
 if (GET() == 17) { VehicleSpawner("Kalahari", VEHICLE_KALAHARI); }
 if (GET() == 18) { VehicleSpawner("Dubsta 6x6", VEHICLE_DUBSTA3); }
 if (GET() == 19) { VehicleSpawner("Monster Truck", VEHICLE_MONSTER); }
 if (GET() == 20) { VehicleSpawner("Insurgent", VEHICLE_INSURGENT2); }
 if (GET() == 21) { VehicleSpawner("Insurgent - Pick Up", VEHICLE_INSURGENT); }
 if (GET() == 22) { VehicleSpawner("Ute With Gun", VEHICLE_TECHNICAL); }
 if (GET() == 23) { VehicleSpawner("Brawler", VEHICLE_BRAWLER); }
}
else if (NumMenu == CommercialMenu) 
{
AddTitle("Commercial");
addOption("Benson", "commonmenutu", "custom_mission", 0, "");
addOption("Biff", "commonmenutu", "custom_mission", 0, "");
addOption("Hauler", "commonmenutu", "custom_mission", 0, "");
addOption("Mule3", "commonmenutu", "custom_mission", 0, "");
addOption("Mule - Drop Down Trunk", "commonmenutu", "custom_mission", 0, "");
addOption("Mule", "commonmenutu", "custom_mission", 0, "");
addOption("Packer", "commonmenutu", "custom_mission", 0, "");
addOption("Phantom", "commonmenutu", "custom_mission", 0, "");
addOption("Pounder", "commonmenutu", "custom_mission", 0, "");
addOption("Stockade", "commonmenutu", "custom_mission", 0, "");
addOption("Stockade - Snowy", "commonmenutu", "custom_mission", 0, "");

if (GET() == 1) { VehicleSpawner("Benson", VEHICLE_BENSON); }
 if (GET() == 2) { VehicleSpawner("Biff", VEHICLE_BIFF); }
 if (GET() == 3) { VehicleSpawner("Hauler", VEHICLE_HAULER); }
 if (GET() == 4) { VehicleSpawner("Mule3", VEHICLE_MULE3); }
 if (GET() == 5) { VehicleSpawner("Mule - Drop Down Trunk", VEHICLE_MULE2); }
 if (GET() == 6) { VehicleSpawner("Mule", VEHICLE_MULE); }
 if (GET() == 7) { VehicleSpawner("Packer", VEHICLE_PACKER); }
 if (GET() == 8) { VehicleSpawner("Phantom", VEHICLE_PHANTOM); }
 if (GET() == 9) { VehicleSpawner("Pounder", VEHICLE_POUNDER); }
 if (GET() == 10) { VehicleSpawner("Stockade", VEHICLE_STOCKADE); }
 if (GET() == 11) { VehicleSpawner("Stockade - Snowy", VEHICLE_STOCKADE3); }
}
else if (NumMenu == ServiceMenu) 
{
AddTitle("Service");
addOption("Bus", "commonmenutu", "custom_mission", 0, "");
addOption("Coach", "commonmenutu", "custom_mission", 0, "");
addOption("Airbus", "commonmenutu", "custom_mission", 0, "");
addOption("Rental Bus", "commonmenutu", "custom_mission", 0, "");
addOption("Cab", "commonmenutu", "custom_mission", 0, "");
addOption("Trash", "commonmenutu", "custom_mission", 0, "");
addOption("Trash - Rusty", "commonmenutu", "custom_mission", 0, "");
addOption("Tour Bus", "commonmenutu", "custom_mission", 0, "");

if (GET() == 1) { VehicleSpawner("Bus", VEHICLE_BUS); }
 if (GET() == 2) { VehicleSpawner("Coach", VEHICLE_COACH); }
 if (GET() == 3) { VehicleSpawner("Airbus", VEHICLE_AIRBUS); }
 if (GET() == 4) { VehicleSpawner("Rental Bus", VEHICLE_RENTALBUS); }
 if (GET() == 5) { VehicleSpawner("Cab", VEHICLE_TAXI); }
 if (GET() == 6) { VehicleSpawner("Trash", VEHICLE_TRASH); }
 if (GET() == 7) { VehicleSpawner("Trash - Rusty", VEHICLE_TRASH2); }
 if (GET() == 8) { VehicleSpawner("Tour Bus", VEHICLE_TOURBUS); }
}
else if (NumMenu == UtilityMenu) 
{
AddTitle("Utility");
addOption("Airtug", "commonmenutu", "custom_mission", 0, "");
addOption("GOLFCART", "commonmenutu", "custom_mission", 0, "");
addOption("GOLFCART - Old", "commonmenutu", "custom_mission", 0, "");
addOption("Docktug", "commonmenutu", "custom_mission", 0, "");
addOption("Forklift", "commonmenutu", "custom_mission", 0, "");
addOption("Lawn Mower", "commonmenutu", "custom_mission", 0, "");
addOption("Ripley", "commonmenutu", "custom_mission", 0, "");
addOption("Sadler", "commonmenutu", "custom_mission", 0, "");
addOption("Sadler - Snowy", "commonmenutu", "custom_mission", 0, "");
addOption("Scrap", "commonmenutu", "custom_mission", 0, "");
addOption("Tractor", "commonmenutu", "custom_mission", 0, "");
addOption("Tractor - Old", "commonmenutu", "custom_mission", 0, "");
addOption("Tractor - Snowy", "commonmenutu", "custom_mission", 0, "");
addOption("Tow Truck", "commonmenutu", "custom_mission", 0, "");
addOption("Tow Truck - Small", "commonmenutu", "custom_mission", 0, "");
addOption("Basket", "commonmenutu", "custom_mission", 0, "");
addOption("Utility Ute - Gas", "commonmenutu", "custom_mission", 0, "");
addOption("Utility Ute - Landscape", "commonmenutu", "custom_mission", 0, "");

if (GET() == 1) { VehicleSpawner("Airtug", VEHICLE_AIRTUG); }
 if (GET() == 2) { VehicleSpawner("GOLFCART", VEHICLE_CADDY); }
 if (GET() == 3) { VehicleSpawner("GOLFCART - Old", VEHICLE_CADDY2); }
 if (GET() == 4) { VehicleSpawner("Docktug", VEHICLE_DOCKTUG); }
 if (GET() == 5) { VehicleSpawner("Forklift", VEHICLE_FORKLIFT); }
 if (GET() == 6) { VehicleSpawner("Lawn Mower", VEHICLE_MOWER); }
 if (GET() == 7) { VehicleSpawner("Ripley", VEHICLE_RIPLEY); }
 if (GET() == 8) { VehicleSpawner("Sadler", VEHICLE_SADLER); }
 if (GET() == 9) { VehicleSpawner("Sadler - Snowy", VEHICLE_SADLER2); }
 if (GET() == 10) { VehicleSpawner("Scrap", VEHICLE_SCRAP); }
 if (GET() == 11) { VehicleSpawner("Tractor", VEHICLE_TRACTOR2); }
 if (GET() == 12) { VehicleSpawner("Tractor - Old", VEHICLE_TRACTOR); }
 if (GET() == 13) { VehicleSpawner("Tractor - Snowy", VEHICLE_TRACTOR3); }
 if (GET() == 14) { VehicleSpawner("Tow Truck", VEHICLE_TOWTRUCK); }
 if (GET() == 15) { VehicleSpawner("Tow Truck - Small", VEHICLE_TOWTRUCK2); }
 if (GET() == 16) { VehicleSpawner("Basket", VEHICLE_UTILLITRUCK); }
 if (GET() == 17) { VehicleSpawner("Utility Ute - Gas", VEHICLE_UTILLITRUCK2); }
 if (GET() == 18) { VehicleSpawner("Utility Ute - Landscape", VEHICLE_UTILLITRUCK3); }
}
else if (NumMenu == IndustrialMenu) 
{
AddTitle("Industrial");
addOption("Bulldozer", "commonmenutu", "custom_mission", 0, "");
addOption("Cutter", "commonmenutu", "custom_mission", 0, "");
addOption("Dump truck", "commonmenutu", "custom_mission", 0, "");
addOption("Rubble", "commonmenutu", "custom_mission", 0, "");
addOption("FlatBed", "commonmenutu", "custom_mission", 0, "");
addOption("Handler", "commonmenutu", "custom_mission", 0, "");
addOption("Mixer", "commonmenutu", "custom_mission", 0, "");
addOption("Mixer - Wheels", "commonmenutu", "custom_mission", 0, "");
addOption("Tipper", "commonmenutu", "custom_mission", 0, "");
addOption("Tipper - 10 Wheeler", "commonmenutu", "custom_mission", 0, "");
addOption("Guardian", "commonmenutu", "custom_mission", 0, "");

if (GET() == 1) { VehicleSpawner("Bulldozer", VEHICLE_BULLDOZER); }
 if (GET() == 2) { VehicleSpawner("Cutter", VEHICLE_CUTTER); }
 if (GET() == 3) { VehicleSpawner("Dump truck", VEHICLE_DUMP); }
 if (GET() == 4) { VehicleSpawner("Rubble", VEHICLE_RUBBLE); }
 if (GET() == 5) { VehicleSpawner("FlatBed", VEHICLE_FLATBED); }
 if (GET() == 6) { VehicleSpawner("Handler", VEHICLE_HANDLER); }
 if (GET() == 7) { VehicleSpawner("Mixer", VEHICLE_MIXER); }
 if (GET() == 8) { VehicleSpawner("Mixer - Wheels", VEHICLE_MIXER2); }
 if (GET() == 9) { VehicleSpawner("Tipper", VEHICLE_TIPTRUCK); }
 if (GET() == 10) { VehicleSpawner("Tipper - 10 Wheeler", VEHICLE_TIPTRUCK2); }
 if (GET() == 11) { VehicleSpawner("Guardian", VEHICLE_GUARDIAN); }
}
else if (NumMenu == EmergencyMenu)
 {
AddTitle("Emergency");
addOption("Ambulance", "commonmenutu", "custom_mission", 0, "");
addOption("Police Transporter", "commonmenutu", "custom_mission", 0, "");
addOption("Undercover Buffalo", "commonmenutu", "custom_mission", 0, "");
addOption("Undercover Granger", "commonmenutu", "custom_mission", 0, "");
addOption("Undercover Cruizer", "commonmenutu", "custom_mission", 0, "");
addOption("Fire Truck", "commonmenutu", "custom_mission", 0, "");
addOption("Life Guard", "commonmenutu", "custom_mission", 0, "");
addOption("Prison Bus", "commonmenutu", "custom_mission", 0, "");
addOption("Police Stanier", "commonmenutu", "custom_mission", 0, "");
addOption("Police Buffalo", "commonmenutu", "custom_mission", 0, "");
addOption("Police Interceptor", "commonmenutu", "custom_mission", 0, "");
addOption("Police SUV - Snowy", "commonmenutu", "custom_mission", 0, "");
addOption("Police Cruizer - Snowy", "commonmenutu", "custom_mission", 0, "");
addOption("Park Ranger", "commonmenutu", "custom_mission", 0, "");
addOption("Riot", "commonmenutu", "custom_mission", 0, "");
addOption("Country Police - Cruizer", "commonmenutu", "custom_mission", 0, "");
addOption("Country Police - SUV", "commonmenutu", "custom_mission", 0, "");
addOption("Police Bike", "commonmenutu", "custom_mission", 0, "");

if (GET() == 1) { VehicleSpawner("Ambulance", VEHICLE_AMBULANCE); }
 if (GET() == 2) { VehicleSpawner("Police Transporter", VEHICLE_POLICET); }
 if (GET() == 3) { VehicleSpawner("Undercover Buffalo", VEHICLE_FBI); }
 if (GET() == 4) { VehicleSpawner("Undercover Granger", VEHICLE_FBI2); }
 if (GET() == 5) { VehicleSpawner("Undercover Cruizer", VEHICLE_POLICE4); }
 if (GET() == 6) { VehicleSpawner("Fire Truck", VEHICLE_FIRETRUK); }
 if (GET() == 7) { VehicleSpawner("Life Guard", VEHICLE_LGUARD); }
 if (GET() == 8) { VehicleSpawner("Prison Bus", VEHICLE_PBUS); }
 if (GET() == 9) { VehicleSpawner("Police Stanier", VEHICLE_POLICE); }
 if (GET() == 10) { VehicleSpawner("Police Buffalo", VEHICLE_POLICE2); }
 if (GET() == 11) { VehicleSpawner("Police Interceptor", VEHICLE_POLICE3); }
 if (GET() == 12) { VehicleSpawner("Police SUV - Snowy", VEHICLE_POLICEOLD1); }
 if (GET() == 13) { VehicleSpawner("Police Cruizer - Snowy", VEHICLE_POLICEOLD2); }
 if (GET() == 14) { VehicleSpawner("Park Ranger", VEHICLE_PRANGER); }
 if (GET() == 15) { VehicleSpawner("Riot", VEHICLE_RIOT); }
 if (GET() == 16) { VehicleSpawner("Country Police - Cruizer", VEHICLE_SHERIFF); }
 if (GET() == 17) { VehicleSpawner("Country Police - SUV", VEHICLE_SHERIFF2); }
 if (GET() == 18) { VehicleSpawner("Police Bike", VEHICLE_POLICEB); }
}
else if (NumMenu == MilitaryMenu) 
{
AddTitle("Military");
addOption("Barracks Transport", "commonmenutu", "custom_mission", 0, "");
addOption("Barracks Transport Dark", "commonmenutu", "custom_mission", 0, "");
addOption("Barracks Truck", "commonmenutu", "custom_mission", 0, "");
addOption("Crusader", "commonmenutu", "custom_mission", 0, "");
addOption("Rhino", "commonmenutu", "custom_mission", 0, "");

if (GET() == 1) { VehicleSpawner("Barracks Transport", VEHICLE_BARRACKS); }
 if (GET() == 2) { VehicleSpawner("Barracks Transport Dark", VEHICLE_BARRACKS3); }
 if (GET() == 3) { VehicleSpawner("Barracks Truck", VEHICLE_BARRACKS2); }
 if (GET() == 4) { VehicleSpawner("Crusader", VEHICLE_CRUSADER); }
 if (GET() == 5) { VehicleSpawner("Rhino", VEHICLE_RHINO); }
}
else if (NumMenu == MotorbikesMenu)
{
AddTitle("Motorcycles");
addOption("Sanchez", "commonmenutu", "custom_mission", 0, "");
addOption("Sanchez - Livary", "commonmenutu", "custom_mission", 0, "");
addOption("Akuma", "commonmenutu", "custom_mission", 0, "");
addOption("Carbon RS", "commonmenutu", "custom_mission", 0, "");
addOption("Bagger", "commonmenutu", "custom_mission", 0, "");
addOption("Bati", "commonmenutu", "custom_mission", 0, "");
addOption("Bati - Livary", "commonmenutu", "custom_mission", 0, "");
addOption("Ruffian", "commonmenutu", "custom_mission", 0, "");
addOption("Daemon", "commonmenutu", "custom_mission", 0, "");
addOption("Double T", "commonmenutu", "custom_mission", 0, "");
addOption("PCJ", "commonmenutu", "custom_mission", 0, "");
addOption("Vader", "commonmenutu", "custom_mission", 0, "");
addOption("Faggio", "commonmenutu", "custom_mission", 0, "");
addOption("Hexer", "commonmenutu", "custom_mission", 0, "");
addOption("Nemesis", "commonmenutu", "custom_mission", 0, "");
addOption("Thrust", "commonmenutu", "custom_mission", 0, "");
addOption("Sovereign", "commonmenutu", "custom_mission", 0, "");
addOption("Innovation", "commonmenutu", "custom_mission", 0, "");
addOption("Hakuchou", "commonmenutu", "custom_mission", 0, "");
addOption("Enduro", "commonmenutu", "custom_mission", 0, "");
addOption("Lectro", "commonmenutu", "custom_mission", 0, "");
addOption("Vindicator", "commonmenutu", "custom_mission", 0, "");

if (GET() == 1) { VehicleSpawner("Sanchez", VEHICLE_SANCHEZ2); }
 if (GET() == 2) { VehicleSpawner("Sanchez - Livary", VEHICLE_SANCHEZ); }
 if (GET() == 3) { VehicleSpawner("Akuma", VEHICLE_AKUMA); }
 if (GET() == 4) { VehicleSpawner("Carbon RS", VEHICLE_CARBONRS); }
 if (GET() == 5) { VehicleSpawner("Bagger", VEHICLE_BAGGER); }
 if (GET() == 6) { VehicleSpawner("Bati", VEHICLE_BATI); }
 if (GET() == 7) { VehicleSpawner("Bati - Livary", VEHICLE_BATI2); }
 if (GET() == 8) { VehicleSpawner("Ruffian", VEHICLE_RUFFIAN); }
 if (GET() == 9) { VehicleSpawner("Daemon", VEHICLE_DAEMON); }
 if (GET() == 10) { VehicleSpawner("Double T", VEHICLE_DOUBLE); }
 if (GET() == 11) { VehicleSpawner("PCJ", VEHICLE_PCJ); }
 if (GET() == 12) { VehicleSpawner("Vader", VEHICLE_VADER); }
 if (GET() == 13) { VehicleSpawner("Faggio", VEHICLE_FAGGIO2); }
 if (GET() == 14) { VehicleSpawner("Hexer", VEHICLE_HEXER); }
 if (GET() == 15) { VehicleSpawner("Nemesis", VEHICLE_NEMESIS); }
 if (GET() == 16) { VehicleSpawner("Thrust", VEHICLE_THRUST); }
 if (GET() == 17) { VehicleSpawner("Sovereign", VEHICLE_SOVEREIGN); }
 if (GET() == 18) { VehicleSpawner("Innovation", VEHICLE_INNOVATION); }
 if (GET() == 19) { VehicleSpawner("Hakuchou", VEHICLE_HAKUCHOU); }
 if (GET() == 20) { VehicleSpawner("Enduro", VEHICLE_ENDURO); }
 if (GET() == 21) { VehicleSpawner("Lectro", VEHICLE_LECTRO); }
 if (GET() == 22) { VehicleSpawner("Vindicator", VEHICLE_VINDICATOR); }
}
else if (NumMenu == BikesMenu) 
{
AddTitle("Cycles");
addOption("Scorcher", "commonmenutu", "custom_mission", 0, "");
addOption("Wippet", "commonmenutu", "custom_mission", 0, "");
addOption("Endurex", "commonmenutu", "custom_mission", 0, "");
addOption("Tri-Cycle", "commonmenutu", "custom_mission", 0, "");
addOption("Fixter", "commonmenutu", "custom_mission", 0, "");
addOption("Cruiser", "commonmenutu", "custom_mission", 0, "");
addOption("BMX", "commonmenutu", "custom_mission", 0, "");

if (GET() == 1) { VehicleSpawner("Scorcher", VEHICLE_SCORCHER); }
 if (GET() == 2) { VehicleSpawner("Wippet", VEHICLE_TRIBIKE); }
 if (GET() == 3) { VehicleSpawner("Endurex", VEHICLE_TRIBIKE2); }
 if (GET() == 4) { VehicleSpawner("Tri-Cycle", VEHICLE_TRIBIKE3); }
 if (GET() == 5) { VehicleSpawner("Fixter", VEHICLE_FIXTER); }
 if (GET() == 6) { VehicleSpawner("Cruiser", VEHICLE_CRUISER); }
 if (GET() == 7) { VehicleSpawner("BMX", VEHICLE_BMX); }
}
else if (NumMenu == PlanesMenu) 
{
AddTitle("Planes");
addOption("Blimp", "commonmenutu", "custom_mission", 0, "");
addOption("Cuban 800", "commonmenutu", "custom_mission", 0, "");
addOption("Duster", "commonmenutu", "custom_mission", 0, "");
addOption("Stunt", "commonmenutu", "custom_mission", 0, "");
addOption("Mammatus", "commonmenutu", "custom_mission", 0, "");
addOption("Jet", "commonmenutu", "custom_mission", 0, "");
addOption("Shamal", "commonmenutu", "custom_mission", 0, "");
addOption("Luxor", "commonmenutu", "custom_mission", 0, "");
addOption("Luxor - Gold", "commonmenutu", "custom_mission", 0, "");
addOption("Titan", "commonmenutu", "custom_mission", 0, "");
addOption("Lazer", "commonmenutu", "custom_mission", 0, "");
addOption("Cargo Plane", "commonmenutu", "custom_mission", 0, "");
addOption("Velum", "commonmenutu", "custom_mission", 0, "");
addOption("Velum - 5 seater", "commonmenutu", "custom_mission", 0, "");
addOption("Vestra", "commonmenutu", "custom_mission", 0, "");
addOption("Besra", "commonmenutu", "custom_mission", 0, "");
addOption("Military Jet", "commonmenutu", "custom_mission", 0, "");
addOption("Hydra", "commonmenutu", "custom_mission", 0, "");

if (GET() == 1) { VehicleSpawner("Blimp", VEHICLE_BLIMP); }
 if (GET() == 2) { VehicleSpawner("Cuban 800", VEHICLE_CUBAN800); }
 if (GET() == 3) { VehicleSpawner("Duster", VEHICLE_DUSTER); }
 if (GET() == 4) { VehicleSpawner("Stunt", VEHICLE_STUNT); }
 if (GET() == 5) { VehicleSpawner("Mammatus", VEHICLE_MAMMATUS); }
 if (GET() == 6) { VehicleSpawner("Jet", VEHICLE_JET); }
 if (GET() == 7) { VehicleSpawner("Shamal", VEHICLE_SHAMAL); }
 if (GET() == 8) { VehicleSpawner("Luxor", VEHICLE_LUXOR); }
 if (GET() == 9) { VehicleSpawner("Luxor - Gold", VEHICLE_LUXOR2); }
 if (GET() == 10) { VehicleSpawner("Titan", VEHICLE_TITAN); }
 if (GET() == 11) { VehicleSpawner("Lazer", VEHICLE_LAZER); }
 if (GET() == 12) { VehicleSpawner("Cargo Plane", VEHICLE_CARGOPLANE); }
 if (GET() == 13) { VehicleSpawner("Velum", VEHICLE_VELUM); }
 if (GET() == 14) { VehicleSpawner("Velum - 5 seater", VEHICLE_VELUM2); }
 if (GET() == 15) { VehicleSpawner("Vestra", VEHICLE_VESTRA); }
 if (GET() == 16) { VehicleSpawner("Besra", VEHICLE_BESRA); }
 if (GET() == 17) { VehicleSpawner("Military Jet", VEHICLE_MILJET); }
 if (GET() == 18) { VehicleSpawner("Hydra", VEHICLE_HYDRA); }
}
else if (NumMenu == HelicoptersMenu) 
{
AddTitle("Helicopters");
addOption("Annihlator", "commonmenutu", "custom_mission", 0, "");
addOption("Buzzard", "commonmenutu", "custom_mission", 0, "");
addOption("Buzzard - Weaponized", "commonmenutu", "custom_mission", 0, "");
addOption("Cargobob", "commonmenutu", "custom_mission", 0, "");
addOption("Cargobob - Medical", "commonmenutu", "custom_mission", 0, "");
addOption("Cargobob - Trevors", "commonmenutu", "custom_mission", 0, "");
addOption("Skylift", "commonmenutu", "custom_mission", 0, "");
addOption("Maverick", "commonmenutu", "custom_mission", 0, "");
addOption("Maverick - Emergency", "commonmenutu", "custom_mission", 0, "");
addOption("Frogger", "commonmenutu", "custom_mission", 0, "");
addOption("Frogger - Trevor", "commonmenutu", "custom_mission", 0, "");
addOption("Swift", "commonmenutu", "custom_mission", 0, "");
addOption("Swift - Gold", "commonmenutu", "custom_mission", 0, "");
addOption("Savage", "commonmenutu", "custom_mission", 0, "");
addOption("Valkyrie", "commonmenutu", "custom_mission", 0, "");

if (GET() == 1) { VehicleSpawner("Annihlator", VEHICLE_ANNIHILATOR); }
 if (GET() == 2) { VehicleSpawner("Buzzard", VEHICLE_BUZZARD2); }
 if (GET() == 3) { VehicleSpawner("Buzzard - Weaponized", VEHICLE_BUZZARD); }
 if (GET() == 4) { VehicleSpawner("Cargobob", VEHICLE_CARGOBOB); }
 if (GET() == 5) { VehicleSpawner("Cargobob - Medical", VEHICLE_CARGOBOB2); }
 if (GET() == 6) { VehicleSpawner("Cargobob - Trevors", VEHICLE_CARGOBOB3); }
 if (GET() == 7) { VehicleSpawner("Skylift", VEHICLE_SKYLIFT); }
 if (GET() == 8) { VehicleSpawner("Maverick", VEHICLE_MAVERICK); }
 if (GET() == 9) { VehicleSpawner("Maverick - Emergency", VEHICLE_POLMAV); }
 if (GET() == 10) { VehicleSpawner("Frogger", VEHICLE_FROGGER); }
 if (GET() == 11) { VehicleSpawner("Frogger - Trevor", VEHICLE_FROGGER2); }
 if (GET() == 12) { VehicleSpawner("Swift", VEHICLE_SWIFT); }
 if (GET() == 13) { VehicleSpawner("Swift - Gold", VEHICLE_SWIFT2); }
 if (GET() == 14) { VehicleSpawner("Savage", VEHICLE_SAVAGE); }
 if (GET() == 15) { VehicleSpawner("Valkyrie", VEHICLE_VALKYRIE); }
}
else if (NumMenu == BoatsMenu) 
{
AddTitle("Boats");
addOption("Squalo", "commonmenutu", "custom_mission", 0, "");
addOption("Marquis", "commonmenutu", "custom_mission", 0, "");
addOption("Dinghy", "commonmenutu", "custom_mission", 0, "");
addOption("Dinghy - 2 Seater", "commonmenutu", "custom_mission", 0, "");
addOption("Dinghy - Map on dash", "commonmenutu", "custom_mission", 0, "");
addOption("JetMax", "commonmenutu", "custom_mission", 0, "");
addOption("Police Boat", "commonmenutu", "custom_mission", 0, "");
addOption("Tropic", "commonmenutu", "custom_mission", 0, "");
addOption("Jet Ski", "commonmenutu", "custom_mission", 0, "");
addOption("Jet Ski - Life Guard", "commonmenutu", "custom_mission", 0, "");
addOption("Submarine", "commonmenutu", "custom_mission", 0, "");
addOption("Suntrap", "commonmenutu", "custom_mission", 0, "");
addOption("Speeder", "commonmenutu", "custom_mission", 0, "");
addOption("Toro", "commonmenutu", "custom_mission", 0, "");

if (GET() == 1) { VehicleSpawner("Squalo", VEHICLE_SQUALO); }
if (GET() == 2) { VehicleSpawner("Marquis", VEHICLE_MARQUIS); }
if (GET() == 3) { VehicleSpawner("Dinghy", VEHICLE_DINGHY); }
if (GET() == 4) { VehicleSpawner("Dinghy - 2 Seater", VEHICLE_DINGHY2); }
if (GET() == 5) { VehicleSpawner("Dinghy - Map on dash", VEHICLE_DINGHY3); }
 if (GET() == 6) { VehicleSpawner("JetMax", VEHICLE_JETMAX); }
if (GET() == 7) { VehicleSpawner("Police Boat", VEHICLE_PREDATOR); }
 if (GET() == 8) { VehicleSpawner("Tropic", VEHICLE_TROPIC); }
 if (GET() == 9) { VehicleSpawner("Jet Ski", VEHICLE_SEASHARK); }
 if (GET() == 10) { VehicleSpawner("Jet Ski - Life Guard", VEHICLE_SEASHARK2); }
 if (GET() == 11) { VehicleSpawner("Submarine", VEHICLE_SUBMERSIBLE); }
 if (GET() == 12) { VehicleSpawner("Suntrap", VEHICLE_SUNTRAP); }
 if (GET() == 13) { VehicleSpawner("Speeder", VEHICLE_SPEEDER); }
 if (GET() == 14) { VehicleSpawner("Toro", VEHICLE_TORO); }
}
else if (NumMenu == Network_MainMenu)
{
AddTitle(players[SELECTED_INDEX].gamertag); 

addOption("Teleport To Player", "commonmenu", "shop_gunclub_icon_a", 0, "");
if (currentOption == optionCount && GET())
{
	vector3 coords = GET_ENTITY_COORDS(players[SELECTED_INDEX].ped, true);
	SET_ENTITY_COORDS(PLAYER_PED_ID(), coords.x, coords.y, coords.z, false, false, false, false);
}

addOption("Teleport Player To Me", "commonmenu", "shop_gunclub_icon_a", 0, "");
if (currentOption == optionCount && GET())
{
	vector3 myCoords = GET_ENTITY_COORDS(PLAYER_PED_ID(), true);
	SET_ENTITY_COORDS(players[SELECTED_INDEX].ped, myCoords.x, myCoords.y, myCoords.z, false, false, false, false);
}

addOption("Kick Player", "commonmenu", "shop_lock", 0, "");
if (currentOption == optionCount && GET())
{
	NETWORK_SESSION_KICK_PLAYER(players[SELECTED_INDEX].id);
}

if (IS_CONTROL_JUST_PRESSED(0, BUTTON_BACK))
{
	ChangeMenu(OnlinePlayers);
}
}
else if(NumMenu == SubMenu4)
	{
		AddTitle("SubMenu 4");
		addOption("Give Weapons", "commonmenutu", "custom_mission", 0, "");
		addOption("Give All Components", "commonmenutu", "custom_mission", 0, "");
		addOption("Remove All Weapons", "commonmenutu", "custom_mission", 0, "");
		if (GET() == 1)
		{
			GiveMeWeapons();
		}
		else if (GET() == 2)
		{
			GiveMecomponentWeapons();
		}
		else if (GET() == 3)
		{
			REMOVE_ALL_PED_WEAPONS(PLAYER_PED_ID(), true);
			print("~g~mchaw ga3 slahat.", 3000);
		}

	
		}
else if (NumMenu == AnimationMenu)
	{
	AddTitle("Animation Menu");
	addOption("Action Animations", "commonmenutu", "custom_mission", 1, "");
	addOption("Sport Animations", "commonmenutu", "custom_mission", 1, "");
	addOption("Stop Animation", "commonmenutu", "custom_mission", 1, "");
	if (GET() == 1)
	{
		ChangeMenu(ActionAnimations);
	}
	if (GET() == 2)
	{
		ChangeMenu(SportAnimations);
	}
	if (GET() == 3)
	{
		StopAnimation();
	}
	}
else if (NumMenu == ActionAnimations)
	{
	AddTitle("Action Animations");
	addOption("Surrender", "commonmenutu", "custom_mission", 1, "");
	addOption("Salute", "commonmenutu", "custom_mission", 1, "");
	addOption("Middle Finger", "commonmenutu", "custom_mission", 1, "");
	addOption("Jerk Off", "commonmenutu", "custom_mission", 1, "");
	addOption("Smoking", "commonmenutu", "custom_mission", 1, "");
	addOption("Drinking", "commonmenutu", "custom_mission", 1, "");
	addOption("Sit Down", "commonmenutu", "custom_mission", 1, "");
	addOption("Lean Wall", "commonmenutu", "custom_mission", 1, "");
	if (GET() == 1)
	{
		PlayAnimation("random@arrests@busted", "idle_a");
	}
	if (GET() == 2)
	{
		PlayAnimation("anim@mp_player_intcelebrationmale@salute", "salute");
	}
	if (GET() == 3)
	{
		PlayAnimation("anim@mp_player_intcelebrationmale@finger", "finger");
	}
	if (GET() == 4)
	{
		PlayAnimation("anim@mp_player_intcelebrationmale@wank", "wank");
	}
	if (GET() == 5)
	{
		PlayAnimation("amb@world_human_smoking@male@male_a@enter", "enter");
	}
	if (GET() == 6)
	{
		PlayAnimation("amb@world_human_drinking@coffee@male@idle_a", "idle_c");
	}
	if (GET() == 7)
	{
		PlayAnimation("anim@heists@fleeca_bank@ig_7_jetski_owner", "owner_idle");
	}
	if (GET() == 8)
	{
		PlayAnimation("amb@world_human_leaning@male@wall@back@legs_crossed@base", "base");
	}
	}
else if (NumMenu == SportAnimations)
	{
	AddTitle("Sport Animations");
	addOption("Push Ups", "commonmenutu", "custom_mission", 1, "");
	addOption("Sit Ups", "commonmenutu", "custom_mission", 1, "");
	addOption("Yoga", "commonmenutu", "custom_mission", 1, "");
	addOption("Muscle Pose", "commonmenutu", "custom_mission", 1, "");
	addOption("Golf Swing", "commonmenutu", "custom_mission", 1, "");
	addOption("Tennis Swing", "commonmenutu", "custom_mission", 1, "");

	addOption("Weightlifting", "commonmenutu", "custom_mission", 1, "");
	if (GET() == 1)
	{
		PlayAnimation("amb@world_human_push_ups@male@base", "base");
	}
	if (GET() == 2)
	{
		PlayAnimation("amb@world_human_sit_ups@male@base", "base");
	}
	if (GET() == 3)
	{
		PlayAnimation("amb@world_human_yoga@male@base", "base_a");
	}
	if (GET() == 4)
	{
		PlayAnimation("amb@world_human_muscle_flex@arms_at_side@base", "base");
	}
	if (GET() == 5)
	{
		PlayAnimation("rcmnigel1d", "swing_a_mark");
	}
	if (GET() == 6)
	{
		PlayAnimation("move_weapon@jerrycan@generic", "idle");
	}

	if (GET() == 8)
	{
		PlayAnimation("amb@world_human_muscle_free_weights@male@barbell@base", "base");
	}
	}
	else if (NumMenu == OnlinePlayers)
	{
	AddTitle("Network Players");
	NetworkSystem();
	for (int i = 0; i <= 15; i++)
	{
		int netHandle[76];
		char* name = GET_PLAYER_NAME(i);
		NETWORK_HANDLE_FROM_PLAYER(i, &netHandle[0], 13);

		if (NETWORK_IS_FRIEND(&netHandle[0]) && DOES_ENTITY_EXIST(GET_PLAYER_PED(i)))
		{
			SPRITE("commonmenu", "shop_franklin_icon_a", 0.8400, (i * 0.030f + 0.1760f), 0.030, 0.030, 0, 255, 255, 255, 255);
			addNetworkPlayer(name, 255, 255, 255, i);
		}
		else if (!NETWORK_IS_PLAYER_ACTIVE(i))
			addNetworkPlayer("Not Active Player", 169, 169, 169, i);
		else if (NETWORK_IS_PLAYER_ACTIVE(i))
			addNetworkPlayer(name, 255, 255, 255, i);
	}

	if (PressX == true && NETWORK_IS_PLAYER_ACTIVE(currentOption - 1))
	{
		SELECTED_INDEX = currentOption - 1;
		ChangeMenu(Network_MainMenu);
	}
	}
	else if (NumMenu == Credits)
	{
		AddTitle("Credits");
		addOption("by Mstafa", "", "", 1, "");
	}

	Setup_System();
	if(NumMenu != Closed)
		SetupActions();

}


void main()
{
	SONG = "TRV4_START";
	_SET_NOTIFICATION_TEXT_ENTRY("STRING");
    ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME("mrhba bik fl Mod by mstafa");
    _SET_NOTIFICATION_MESSAGE_CLAN_TAG_2("CHAR_SOCIAL_CLUB", "CHAR_SOCIAL_CLUB", 1, 7, "~r~PS3HUB", "", 1, "DSCORD*", 8);
    _DRAW_NOTIFICATION(5000, 1);
	*(double*)0x424CF8 = 0x4014000000000000;//Limited Mspeed Bypsss to 5.0
	*(double*)0x424CF0 = 0x0000000000000000;//Limited Mspeed Bypsss to 0.0
	do
	{
	REQUEST_STREAMED_TEXTURE_DICT("hunting", false);
	REQUEST_STREAMED_TEXTURE_DICT("timerbars", false);
	REQUEST_STREAMED_TEXTURE_DICT("mpleaderboard", false);
	REQUEST_STREAMED_TEXTURE_DICT("mpinventory", false);
	REQUEST_STREAMED_TEXTURE_DICT("mprankbadge", false);
	REQUEST_STREAMED_TEXTURE_DICT("mpoverview", false);
	REQUEST_STREAMED_TEXTURE_DICT("commonmenu", false);
	REQUEST_STREAMED_TEXTURE_DICT("commonmenutu", false);
	REQUEST_STREAMED_TEXTURE_DICT("erootiik", false);
	REQUEST_STREAMED_TEXTURE_DICT("shared", false);
	REQUEST_STREAMED_TEXTURE_DICT("mpcarhud", false);
	REQUEST_STREAMED_TEXTURE_DICT("speedo", 1);
		SetupButtons();
		Menu();
		Loop();
		if (NETWORK_IS_GAME_IN_PROGRESS())
        {
	     NETWORK_SET_THIS_SCRIPT_IS_NETWORK_SCRIPT(18, 0, 0);
	     NETWORK_GET_SCRIPT_STATUS();
        }
		
		if(ReadInt32(0x100225F0) == 0x00000001)
		{
			GlareX = 1.1209;
			GlareY = 0.4330;
		}
		if (SetGlobal(2394218 + 550 + 6 , NULL, 1) == 0)
		{
		   *(int*)0x100225F0 = 0x00000001;
			GlareX = 1.1209;
			GlareY = 0.4330;
		}
		if (SetGlobal(2394218 + 550 + 6, NULL, 1) == 0)
			{
				ENABLE_ALL_CONTROL_ACTIONS(2);
				ENABLE_ALL_CONTROL_ACTIONS(0);
				NumMenu = Closed;
			}
	WAIT(0);
	} while(true);
}