#pragma once
#include <MSFS/MSFS_WindowsTypes.h>
using SIMCONNECT_CLIENT_EVENT_ID = unsigned int;
using SIMCONNECT_INPUT_GROUP_ID = unsigned int;
using SIMCONNECT_NOTIFICATION_GROUP_ID = unsigned int;
using SIMCONNECT_DATA_REQUEST_ID = unsigned int;
constexpr int S_OK = 0;
constexpr int E_FAIL = static_cast<int>(0x80004005);
constexpr int SIMCONNECT_RECV_ID_EVENT_FRAME = 1;
constexpr int SIMCONNECT_RECV_ID_EVENT = 2;
constexpr int SIMCONNECT_RECV_ID_EXCEPTION = 3;
constexpr int SIMCONNECT_RECV_ID_SYSTEM_STATE = 4;
constexpr DWORD SIMCONNECT_GROUP_PRIORITY_HIGHEST = 1;
constexpr DWORD SIMCONNECT_GROUP_PRIORITY_STANDARD = 1900000000;
constexpr DWORD SIMCONNECT_STATE_ON = 1;
// Laid out like the SDK's structures.
struct SIMCONNECT_RECV { DWORD dwSize; DWORD dwVersion; DWORD dwID; };
struct SIMCONNECT_RECV_EVENT : SIMCONNECT_RECV { DWORD uGroupID; DWORD uEventID; DWORD dwData; };
struct SIMCONNECT_RECV_EVENT_FRAME : SIMCONNECT_RECV_EVENT { float fFrameRate; float fSimSpeed; };
struct SIMCONNECT_RECV_EXCEPTION : SIMCONNECT_RECV { DWORD dwException; DWORD dwSendID; DWORD dwIndex; };
struct SIMCONNECT_RECV_SYSTEM_STATE : SIMCONNECT_RECV { DWORD dwRequestID; DWORD dwInteger; float fFloat; char szString[260]; };
using DispatchProc = void (*)(SIMCONNECT_RECV*, DWORD, void*);
int SimConnect_Open(HANDLE*, const char*, void*, DWORD, int, DWORD);
int SimConnect_SubscribeToSystemEvent(HANDLE, SIMCONNECT_CLIENT_EVENT_ID, const char*);
int SimConnect_CallDispatch(HANDLE, DispatchProc, void*);
int SimConnect_Close(HANDLE);
int SimConnect_MapClientEventToSimEvent(HANDLE, SIMCONNECT_CLIENT_EVENT_ID, const char* = nullptr);
int SimConnect_AddClientEventToNotificationGroup(HANDLE, SIMCONNECT_NOTIFICATION_GROUP_ID, SIMCONNECT_CLIENT_EVENT_ID, int = 0);
int SimConnect_SetNotificationGroupPriority(HANDLE, SIMCONNECT_NOTIFICATION_GROUP_ID, DWORD);
int SimConnect_ClearNotificationGroup(HANDLE, SIMCONNECT_NOTIFICATION_GROUP_ID);
int SimConnect_MapInputEventToClientEvent_EX1(HANDLE, SIMCONNECT_INPUT_GROUP_ID, const char*, SIMCONNECT_CLIENT_EVENT_ID, DWORD = 0, SIMCONNECT_CLIENT_EVENT_ID = 0, DWORD = 0, int = 0);
int SimConnect_SetInputGroupPriority(HANDLE, SIMCONNECT_INPUT_GROUP_ID, DWORD);
int SimConnect_SetInputGroupState(HANDLE, SIMCONNECT_INPUT_GROUP_ID, DWORD);
int SimConnect_ClearInputGroup(HANDLE, SIMCONNECT_INPUT_GROUP_ID);
int SimConnect_GetLastSentPacketID(HANDLE, DWORD*);
int SimConnect_RequestSystemState(HANDLE, SIMCONNECT_DATA_REQUEST_ID, const char*);
