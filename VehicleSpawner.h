void VehicleOptions()
{
	optionCount = 0;
	AddTitle("VehicleOptions");
	addOption("Delete Vehicle", "commonmenutu", "custom_mission", 0, "");
	addOption("Max Upgrades", "commonmenutu", "custom_mission", 0, "");
	if (GET() == 1)
	{
	int currentvehicle = GET_VEHICLE_PED_IS_USING(PLAYER_PED_ID()); // makes a interger that acts as getting the current vehicle id
	SET_ENTITY_AS_MISSION_ENTITY(currentvehicle, true, true); // sets vehicle as a mission car
	DELETE_VEHICLE(&currentvehicle); // deletes the current vehicle
	}
	else if (GET() == 2)
	{
		int veh = GET_VEHICLE_PED_IS_USING(PLAYER_PED_ID());
		SET_VEHICLE_MOD_KIT(veh, 0);
		SET_VEHICLE_COLOURS(veh, 120, 120);
		SET_VEHICLE_NUMBER_PLATE_TEXT(veh, "OMARGHOST");
		SET_VEHICLE_NUMBER_PLATE_TEXT_INDEX(veh, 4);
		SET_VEHICLE_CUSTOM_PRIMARY_COLOUR(veh, 93, 241, 167);
		TOGGLE_VEHICLE_MOD(veh, 18, 1);
		TOGGLE_VEHICLE_MOD(veh, 22, 1);
		SET_VEHICLE_MOD(veh, 16, 5, 0);
		SET_VEHICLE_MOD(veh, 12, 2, 0);
		SET_VEHICLE_MOD(veh, 11, 3, 0);
		SET_VEHICLE_MOD(veh, 14, 14, 0);
		SET_VEHICLE_MOD(veh, 15, 3, 0);
		SET_VEHICLE_MOD(veh, 13, 2, 0);
		SET_VEHICLE_WHEEL_TYPE(veh, 6);
		SET_VEHICLE_WINDOW_TINT(veh, 5);
		SET_VEHICLE_MOD(veh, 23, 19, 1);
		SET_VEHICLE_MOD(veh, 0, 1, 0);
		SET_VEHICLE_MOD(veh, 1, 1, 0);
		SET_VEHICLE_MOD(veh, 2, 1, 0);
		SET_VEHICLE_MOD(veh, 3, 1, 0);
		SET_VEHICLE_MOD(veh, 4, 1, 0);
		SET_VEHICLE_MOD(veh, 5, 1, 0);
		SET_VEHICLE_MOD(veh, 6, 1, 0);
		SET_VEHICLE_MOD(veh, 7, 1, 0);
		SET_VEHICLE_MOD(veh, 8, 1, 0);
		SET_VEHICLE_MOD(veh, 9, 1, 0);
		SET_VEHICLE_MOD(veh, 10, 1, 0);
	}


}