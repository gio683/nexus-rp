Dialog:D_FASHION(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(listitem == 0)
		{
			if(PlayerToys[playerid][0][toy_model] == 0) return ErrorMsg(playerid, "Kamu tidak memiliki Hat/Helmet!");

			AccountData[playerid][fashionSelected] = 0;
			new status[26];
			if(PlayerToys[playerid][0][toy_status] == 1)
			{
				status = "Sembunyikan";
			}
			else 
			{
				status = "Tampilkan";
			}

			new strings[2080];
			format(strings, sizeof(strings), "Pengaturan\tParameter\n{FFFFFF}Edit Posisi\t(Khusus PC)\n{BABABA}Edit Posisi\t(Khusus Android)\n{FFFFFF}Ubah Posisi Tulang\t(Bone)\n{BABABA}Sumbu X:\t%f\n{FFFFFF}Sumbu Y:\t%f\nSumbu Z:\t%f\n{BABABA}Rotasi X:\t%f\n\
			{FFFFFF}Rotasi Y:\t%f\n{BABABA}Rotasi Z:\t%f\n{FFFFFF}Skala X:\t%f\n{BABABA}Skala Y:\t%f\n{FFFFFF}Skalat Z\t%f\n{BABABA}Hapus\t(pilih jika anda ingin menghapus permanent)\n%s\t(jika ingin di%s)",
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_x], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_y], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_z],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rx], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_ry], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rz],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sx], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sy], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sz],
			status, status);
			Dialog_Show(playerid, D_FASHIONEDIT, DIALOG_STYLE_TABLIST_HEADERS, ""YELLOW""SERVER_NAME""WHITE" - Edit Fashion (Hat/Helmet)", strings, "Pilih", "Batal");
		}
		if(listitem == 1)
		{
			if(PlayerToys[playerid][1][toy_model] == 0)	return ErrorMsg(playerid, "Kamu tidak memiliki Kacamata!");

			AccountData[playerid][fashionSelected] = 1;
			new status[26];
			if(PlayerToys[playerid][1][toy_status] == 1)
			{
				status = "Sembunyikan";
			}
			else 
			{
				status = "Tampilkan";
			}

			new strings[2080];
			format(strings, sizeof(strings), "Pengaturan\tParameter\n{FFFFFF}Edit Posisi\t(Khusus PC)\n{BABABA}Edit Posisi\t(Khusus Android)\n{FFFFFF}Ubah Posisi Tulang\t(Bone)\n{BABABA}Sumbu X:\t%f\n{FFFFFF}Sumbu Y:\t%f\nSumbu Z:\t%f\n{BABABA}Rotasi X:\t%f\n\
			{FFFFFF}Rotasi Y:\t%f\n{BABABA}Rotasi Z:\t%f\n{FFFFFF}Skala X:\t%f\n{BABABA}Skala Y:\t%f\n{FFFFFF}Skalat Z\t%f\n{BABABA}Hapus\t(pilih jika anda ingin menghapus permanent)\n%s\t(jika ingin di%s)",
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_x], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_y], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_z],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rx], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_ry], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rz],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sx], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sy], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sz],
			status, status);
			Dialog_Show(playerid, D_FASHIONEDIT, DIALOG_STYLE_TABLIST_HEADERS, ""YELLOW""SERVER_NAME""WHITE" - Edit Fashion (Kacamata)", strings, "Pilih", "Batal");
		}
		if(listitem == 2)
		{
			if(PlayerToys[playerid][2][toy_model] == 0) return ErrorMsg(playerid, "Kamu tidak memiliki Aksesoris!");

			AccountData[playerid][fashionSelected] = 2;
			new status[26];
			if(PlayerToys[playerid][2][toy_status] == 1)
			{
				status = "Sembunyikan";
			}
			else 
			{
				status = "Tampilkan";
			}

			new strings[2080];
			format(strings, sizeof(strings), "Pengaturan\tParameter\n{FFFFFF}Edit Posisi\t(Khusus PC)\n{BABABA}Edit Posisi\t(Khusus Android)\n{FFFFFF}Ubah Posisi Tulang\t(Bone)\n{BABABA}Sumbu X:\t%f\n{FFFFFF}Sumbu Y:\t%f\nSumbu Z:\t%f\n{BABABA}Rotasi X:\t%f\n\
			{FFFFFF}Rotasi Y:\t%f\n{BABABA}Rotasi Z:\t%f\n{FFFFFF}Skala X:\t%f\n{BABABA}Skala Y:\t%f\n{FFFFFF}Skalat Z\t%f\n{BABABA}Hapus\t(pilih jika anda ingin menghapus permanent)\n%s\t(jika ingin di%s)",
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_x], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_y], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_z],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rx], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_ry], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rz],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sx], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sy], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sz],
			status, status);
			Dialog_Show(playerid, D_FASHIONEDIT, DIALOG_STYLE_TABLIST_HEADERS, ""YELLOW""SERVER_NAME""WHITE" - Edit Fashion (Aksesoris)", strings, "Pilih", "Batal");
		}
		if(listitem == 3)
		{
			if(PlayerToys[playerid][3][toy_model] == 0) return ErrorMsg(playerid, "Kamu tidak memiliki Tas/Koper.");
			
			AccountData[playerid][fashionSelected] = 3;
			new status[26];
			if(PlayerToys[playerid][3][toy_status] == 1)
			{
				status = "Sembunyikan";
			}
			else 
			{
				status = "Tampilkan";
			}

			new strings[2080];
			format(strings, sizeof(strings), "Pengaturan\tParameter\n{FFFFFF}Edit Posisi\t(Khusus PC)\n{BABABA}Edit Posisi\t(Khusus Android)\n{FFFFFF}Ubah Posisi Tulang\t(Bone)\n{BABABA}Sumbu X:\t%f\n{FFFFFF}Sumbu Y:\t%f\nSumbu Z:\t%f\n{BABABA}Rotasi X:\t%f\n\
			{FFFFFF}Rotasi Y:\t%f\n{BABABA}Rotasi Z:\t%f\n{FFFFFF}Skala X:\t%f\n{BABABA}Skala Y:\t%f\n{FFFFFF}Skalat Z\t%f\n{BABABA}Hapus\t(pilih jika anda ingin menghapus permanent)\n%s\t(jika ingin di%s)",
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_x], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_y], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_z],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rx], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_ry], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rz],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sx], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sy], PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sz],
			status, status);
			Dialog_Show(playerid, D_FASHIONEDIT, DIALOG_STYLE_TABLIST_HEADERS, ""YELLOW""SERVER_NAME""WHITE" - Edit Fashion (Tas/Koper)", strings, "Pilih", "Batal");
		}
	}
	return 1;
}

Dialog:D_FASHIONEDIT(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(listitem == 0)
		{
			EditAttachedObject(playerid, AccountData[playerid][fashionSelected]);
			InfoMsg(playerid, "Kamu sekarang meng-edit fashion");
		}
		if(listitem == 1)
		{
			// AccountData[playerid][pOnEditToys] = true;
			// ShowEditTextDraw(playerid);
			ErrorMsg(playerid, "Fitur Ini dalam pengembangan");
		}
		if(listitem == 2)
		{
			Dialog_Show(playerid, D_FASHIONBONE, DIALOG_STYLE_LIST, ""YELLOW""SERVER_NAME""WHITE" - Ubah Tulang (Bone)", "{FFFFFF}Spine\n{BABABA}Head\n{FFFFFF}Left upper arm\n{BABABA}Right upper arm\n{FFFFFF}Left hand\n{BABABA}Right hand\n{FFFFFF}Left thigh\n{BABABA}Right thigh\n{FFFFFF}Left foot\n{BABABA}Right foot\n{FFFFFF}Right calf\n{BABABA}Left calf\n{FFFFFF}Left forearm\n{BABABA}Right forearm\n{FFFFFF}Left shoulder\n{BABABA}Right shoulder\n{FFFFFF}Neck\n{BABABA}Jaw", "Pilih", "Batal");
			// Dialog_Show(playerid, D_FASHIONBONE, DIALOG_STYLE_LIST, ""SERVER_NAME" - Ubah Tulang (Bone)", "{FFFFFF}Spine\n{BABABA}Head\n{FFFFFF}Left upper arm\n{BABABA}Right upper arm\n{FFFFFF}Left hand\n{BABABA}Right hand\n{FFFFFF}Left thigh\n{BABABA}Right thigh\n{FFFFFF}Left foot\n{BABABA}Right foot\n{FFFFFF}Right calf\n{BABABA}Left calf\n{FFFFFF}Left forearm\n{BABABA}Right forearm\n{FFFFFF}Left shoulder\n{BABABA}Right shoulder\n{FFFFFF}Neck\n{BABABA}Jaw", "Pilih", "Bata;");
		}
		if(listitem == 3) // Sumbu X
		{
			new mstr[128];
			format(mstr, sizeof(mstr), ""WHITE_E"Sumbu X (saat ini): %f\n"YELLOW_E"(Masukan Sumbu X yang baru):", PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_x]);
			Dialog_Show(playerid, D_TOYSPOSX, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - Edit Sumbu X", mstr, "Edit", "Cancel");
		}
		if(listitem == 4) // Sumbu Y
		{
			new mstr[128];
			format(mstr, sizeof(mstr), ""WHITE_E"Sumbu Y (saat ini): %f\n"YELLOW_E"(Masukan Sumbu Y yang baru):", PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_y]);
			Dialog_Show(playerid, D_TOYSPOSY, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - Edit Sumbu Y", mstr, "Edit", "Cancel");
		}
		if(listitem == 5) // Sumbu Z
		{
			new mstr[128];
			format(mstr, sizeof(mstr), ""WHITE_E"Sumbu Z (saat ini): %f\n"YELLOW_E"(Masukan Sumbu Z yang baru):{FFFFFF}", PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_z]);
			Dialog_Show(playerid, D_TOYSPOSZ, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - Edit Sumbu Z", mstr, "Edit", "Cancel");
		}
		if(listitem == 6) // Rotasi X
		{
			new mstr[128];
			format(mstr, sizeof(mstr), ""WHITE_E"Rotasi X (saat ini): %f\n"YELLOW_E"(Masukan Rotasi X yang baru):{FFFFFF}", PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rx]);
			Dialog_Show(playerid, D_TOYSPOSRX, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - Edit Rotasi X", mstr, "Edit", "Cancel");
		}
		if(listitem == 7) // Rotasi Y
		{
			new mstr[128];
			format(mstr, sizeof(mstr), ""WHITE_E"Rotasi Y (saat ini): %f\n"YELLOW_E"(Masukan Rotasi Y yang baru):{FFFFFF}", PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_ry]);
			Dialog_Show(playerid, D_TOYSPOSRY, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - Edit Rotasi Y", mstr, "Edit", "Cancel");
		}
		if(listitem == 8) // Rotasi Z
		{
			new mstr[128];
			format(mstr, sizeof(mstr), ""WHITE_E"Rotasi Z (saat ini): %f\n"YELLOW_E"(Masukan Rotasi Z yang baru):{FFFFFF}", PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rz]);
			Dialog_Show(playerid, D_TOYSPOSRZ, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - Edit Rotasi Z", mstr, "Edit", "Cancel");
		}
		if(listitem == 9) // Skala X
		{
			new mstr[128];
			format(mstr, sizeof(mstr), ""WHITE_E"Skala X (saat ini): %f\n"YELLOW_E"(Masukan Skala X yang baru):{FFFFFF}", PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sx]);
			Dialog_Show(playerid, D_TOYSPOSSX, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - Edit Skala X", mstr, "Edit", "Cancel");
		}
		if(listitem == 10) // Skala Y
		{
			new mstr[128];
			format(mstr, sizeof(mstr), ""WHITE_E"Skala Y (saat ini): %f\n"YELLOW_E"(Masukan Skala Y yang baru):{FFFFFF}", PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sy]);
			Dialog_Show(playerid, D_TOYSPOSSY, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - Edit Skala Y", mstr, "Edit", "Cancel");
		}
		if(listitem == 11) // Skala X
		{
			new mstr[128];
			format(mstr, sizeof(mstr), ""WHITE_E"Skala Z (saat ini): %f\n"YELLOW_E"(Masukan Skala Z yang baru):{FFFFFF}", PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sz]);
			Dialog_Show(playerid, D_TOYSPOSSZ, DIALOG_STYLE_INPUT, ""YELLOW""SERVER_NAME""WHITE" - Edit Skala Z", mstr, "Edit", "Cancel");
		}
		if(listitem == 12) // Hapus TOys
		{
			if(IsPlayerAttachedObjectSlotUsed(playerid, AccountData[playerid][fashionSelected]))
			{
				RemovePlayerAttachedObject(playerid, AccountData[playerid][fashionSelected]);
			}
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_model] = 0;
			ErrorMsg(playerid, "Berhasil menghapus fashion!");
			SetPVarInt(playerid, "UpdatedToy", 1);
			TogglePlayerControllable(playerid, true);
		}
		if(listitem == 13)
		{
			if(PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_status] == 1)
			{
				if(IsPlayerAttachedObjectSlotUsed(playerid, AccountData[playerid][fashionSelected]))
				{
					RemovePlayerAttachedObject(playerid, AccountData[playerid][fashionSelected]);
				}
				PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_status] = 0;
				ErrorMsg(playerid, "Fashion diSembunyikan");
			}
			else
			{
				SetPlayerAttachedObject(playerid,
					AccountData[playerid][fashionSelected],
					PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_model],
					PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_bone],
					PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_x],
					PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_y],
					PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_z],
					PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rx],
					PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_ry],
					PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rz],
					PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sx],
					PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sy],
					PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sz]);

				SetPVarInt(playerid, "UpdatedToy", 1);
				PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_status] = 1;
				ErrorMsg(playerid, "Fashion diTampilkan");
			}
		}
	}
	else
	{
		AccountData[playerid][fashionSelected] = -1;
		InfoMsg(playerid, "Anda membatalkan pilihan");
	}
	return 1;
}

Dialog:D_FASHIONBONE(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		listitem++;
		PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_bone] = listitem;
		if(IsPlayerAttachedObjectSlotUsed(playerid, AccountData[playerid][fashionSelected]))
		{
			RemovePlayerAttachedObject(playerid, AccountData[playerid][fashionSelected]);
		}
		listitem = AccountData[playerid][fashionSelected];
		SetPlayerAttachedObject(playerid,
				listitem,
				PlayerToys[playerid][listitem][toy_model],
				PlayerToys[playerid][listitem][toy_bone],
				PlayerToys[playerid][listitem][toy_x],
				PlayerToys[playerid][listitem][toy_y],
				PlayerToys[playerid][listitem][toy_z],
				PlayerToys[playerid][listitem][toy_rx],
				PlayerToys[playerid][listitem][toy_ry],
				PlayerToys[playerid][listitem][toy_rz],
				PlayerToys[playerid][listitem][toy_sx],
				PlayerToys[playerid][listitem][toy_sy],
				PlayerToys[playerid][listitem][toy_sz]);

		ErrorMsg(playerid, "Berhasil mengganti Tulang (Bone)");
	}
	return 1;
}

Dialog:D_TOYSPOSX(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new Float:posisi = floatstr(inputtext);

		SetPlayerAttachedObject(playerid,
			AccountData[playerid][fashionSelected],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_model],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_bone],
			posisi,
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_y],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_z],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rx],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_ry],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rz],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sx],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sy],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sz]);
			
		PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_x] = posisi;
		SetPVarInt(playerid, "UpdatedToy", 1);
	}
	else
	{
		AccountData[playerid][fashionSelected] = -1;
	}
	return 1;
}

Dialog:D_TOYSPOSY(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new Float:posisi = floatstr(inputtext);

		SetPlayerAttachedObject(playerid,
			AccountData[playerid][fashionSelected],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_model],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_bone],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_x],
			posisi,
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_z],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rx],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_ry],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rz],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sx],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sy],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sz]);
			
		PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_y] = posisi;
		SetPVarInt(playerid, "UpdatedToy", 1);
	}
	else
	{
		AccountData[playerid][fashionSelected] = -1;
	}
	return 1;
}

Dialog:D_TOYSPOSZ(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new Float:posisi = floatstr(inputtext);

		SetPlayerAttachedObject(playerid,
			AccountData[playerid][fashionSelected],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_model],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_bone],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_x],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_y],
			posisi,	
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rx],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_ry],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rz],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sx],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sy],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sz]);
			
		PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_z] = posisi;
		SetPVarInt(playerid, "UpdatedToy", 1);
	}
	else
	{
		AccountData[playerid][fashionSelected] = -1;
	}
	return 1;
}

Dialog:D_TOYSPOSRX(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new Float:posisi = floatstr(inputtext);

		SetPlayerAttachedObject(playerid,
			AccountData[playerid][fashionSelected],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_model],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_bone],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_x],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_y],	
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_z],
			posisi,
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_ry],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rz],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sx],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sy],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sz]);
			
		PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rx] = posisi;
		SetPVarInt(playerid, "UpdatedToy", 1);
	}
	else
	{
		AccountData[playerid][fashionSelected] = -1;
	}
	return 1;
}

Dialog:D_TOYSPOSRY(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new Float:posisi = floatstr(inputtext);

		SetPlayerAttachedObject(playerid,
			AccountData[playerid][fashionSelected],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_model],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_bone],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_x],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_y],	
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_z],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rx],
			posisi,
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rz],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sx],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sy],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sz]);
			
		PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_ry] = posisi;
		SetPVarInt(playerid, "UpdatedToy", 1);
	}
	else
	{
		AccountData[playerid][fashionSelected] = -1;
	}
	return 1;
}

Dialog:D_TOYSPOSRZ(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new Float:posisi = floatstr(inputtext);

		SetPlayerAttachedObject(playerid,
			AccountData[playerid][fashionSelected],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_model],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_bone],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_x],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_y],	
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_z],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rx],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_ry],
			posisi,
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sx],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sy],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sz]);
			
		PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rz] = posisi;
		SetPVarInt(playerid, "UpdatedToy", 1);
	}
	else
	{
		AccountData[playerid][fashionSelected] = -1;
	}
	return 1;
}

Dialog:D_TOYSPOSSX(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new Float:posisi = floatstr(inputtext);

		SetPlayerAttachedObject(playerid,
			AccountData[playerid][fashionSelected],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_model],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_bone],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_x],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_y],	
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_z],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rx],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_ry],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rz],
			posisi,
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sy],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sz]);
			
		PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sx] = posisi;
		SetPVarInt(playerid, "UpdatedToy", 1);
	}
	else
	{
		AccountData[playerid][fashionSelected] = -1;
	}
	return 1;
}

Dialog:D_TOYSPOSSY(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new Float:posisi = floatstr(inputtext);

		SetPlayerAttachedObject(playerid,
			AccountData[playerid][fashionSelected],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_model],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_bone],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_x],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_y],	
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_z],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rx],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_ry],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rz],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sx],
			posisi,
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sz]);
			
		PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sy] = posisi;
		SetPVarInt(playerid, "UpdatedToy", 1);
	}
	else
	{
		AccountData[playerid][fashionSelected] = -1;
	}
	return 1;
}

Dialog:D_TOYSPOSSZ(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new Float:posisi = floatstr(inputtext);

		SetPlayerAttachedObject(playerid,
			AccountData[playerid][fashionSelected],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_model],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_bone],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_x],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_y],	
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_z],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rx],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_ry],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_rz],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sx],
			PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sy],
			posisi);
			
		PlayerToys[playerid][AccountData[playerid][fashionSelected]][toy_sz] = posisi;
		SetPVarInt(playerid, "UpdatedToy", 1);
	}
	else
	{
		AccountData[playerid][fashionSelected] = -1;
	}
	return 1;
}