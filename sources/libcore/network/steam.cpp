#if defined(CAGE_USE_STEAM_SOCKETS) || defined(CAGE_USE_STEAM_SDK)

	#include <steam/isteamnetworkingsockets.h>
	#include <steam/isteamnetworkingutils.h>
	#if defined(CAGE_USE_STEAM_SOCKETS)
		#include <steam/steamnetworkingsockets.h>
	#endif

	#include <vector>

	#include "net.h"

	#include <cage-core/concurrent.h>
	#include <cage-core/math.h>
	#include <cage-core/concurrentQueue.h>
	#include <cage-core/endianness.h>
	#include <cage-core/networkSteam.h>
	#include <cage-core/config.h>

namespace cage
{
	namespace privat
	{
	#if defined(CAGE_USE_STEAM_SOCKETS)
		void initializeAbslLogSink();
	#endif
	}

	namespace detail
	{
		CAGE_API_EXPORT String steamResultToString(EResult r)
		{
			switch (r)
			{
				case k_EResultNone:
					return "none";
				case k_EResultOK:
					return "ok";
				case k_EResultFail:
					return "fail";
				case k_EResultNoConnection:
					return "no connection";
				case k_EResultInvalidPassword:
					return "invalid password";
				case k_EResultLoggedInElsewhere:
					return "logged in elsewhere";
				case k_EResultInvalidProtocolVer:
					return "invalid protocol version";
				case k_EResultInvalidParam:
					return "invalid parameter";
				case k_EResultFileNotFound:
					return "file not found";
				case k_EResultBusy:
					return "busy";
				case k_EResultInvalidState:
					return "invalid state";
				case k_EResultInvalidName:
					return "invalid name";
				case k_EResultInvalidEmail:
					return "invalid email";
				case k_EResultDuplicateName:
					return "duplicate name";
				case k_EResultAccessDenied:
					return "access denied";
				case k_EResultTimeout:
					return "timeout";
				case k_EResultBanned:
					return "banned";
				case k_EResultAccountNotFound:
					return "account not found";
				case k_EResultInvalidSteamID:
					return "invalid steam id";
				case k_EResultServiceUnavailable:
					return "service unavailable";
				case k_EResultNotLoggedOn:
					return "not logged on";
				case k_EResultPending:
					return "pending";
				case k_EResultEncryptionFailure:
					return "encryption failure";
				case k_EResultInsufficientPrivilege:
					return "insufficient privilege";
				case k_EResultLimitExceeded:
					return "limit exceeded";
				case k_EResultRevoked:
					return "revoked";
				case k_EResultExpired:
					return "expired";
				case k_EResultAlreadyRedeemed:
					return "already redeemed";
				case k_EResultDuplicateRequest:
					return "duplicate request";
				case k_EResultAlreadyOwned:
					return "already owned";
				case k_EResultIPNotFound:
					return "ip not found";
				case k_EResultPersistFailed:
					return "persist failed";
				case k_EResultLockingFailed:
					return "locking failed";
				case k_EResultLogonSessionReplaced:
					return "logon session replaced";
				case k_EResultConnectFailed:
					return "connect failed";
				case k_EResultHandshakeFailed:
					return "handshake failed";
				case k_EResultIOFailure:
					return "io failure";
				case k_EResultRemoteDisconnect:
					return "remote disconnect";
				case k_EResultShoppingCartNotFound:
					return "shopping cart not found";
				case k_EResultBlocked:
					return "blocked";
				case k_EResultIgnored:
					return "ignored";
				case k_EResultNoMatch:
					return "no match";
				case k_EResultAccountDisabled:
					return "account disabled";
				case k_EResultServiceReadOnly:
					return "service read only";
				case k_EResultAccountNotFeatured:
					return "account not featured";
				case k_EResultAdministratorOK:
					return "administrator ok";
				case k_EResultContentVersion:
					return "content version";
				case k_EResultTryAnotherCM:
					return "try another cm";
				case k_EResultPasswordRequiredToKickSession:
					return "password required to kick session";
				case k_EResultAlreadyLoggedInElsewhere:
					return "already logged in elsewhere";
				case k_EResultSuspended:
					return "suspended";
				case k_EResultCancelled:
					return "cancelled";
				case k_EResultDataCorruption:
					return "data corruption";
				case k_EResultDiskFull:
					return "disk full";
				case k_EResultRemoteCallFailed:
					return "remote call failed";
				case k_EResultPasswordUnset:
					return "password unset";
				case k_EResultExternalAccountUnlinked:
					return "external account unlinked";
				case k_EResultPSNTicketInvalid:
					return "psn ticket invalid";
				case k_EResultExternalAccountAlreadyLinked:
					return "external account already linked";
				case k_EResultRemoteFileConflict:
					return "remote file conflict";
				case k_EResultIllegalPassword:
					return "illegal password";
				case k_EResultSameAsPreviousValue:
					return "same as previous value";
				case k_EResultAccountLogonDenied:
					return "account logon denied";
				case k_EResultCannotUseOldPassword:
					return "cannot use old password";
				case k_EResultInvalidLoginAuthCode:
					return "invalid login auth code";
				case k_EResultAccountLogonDeniedNoMail:
					return "account logon denied no mail";
				case k_EResultHardwareNotCapableOfIPT:
					return "hardware not capable of ipt";
				case k_EResultIPTInitError:
					return "ipt init error";
				case k_EResultParentalControlRestricted:
					return "parental control restricted";
				case k_EResultFacebookQueryError:
					return "facebook query error";
				case k_EResultExpiredLoginAuthCode:
					return "expired login auth code";
				case k_EResultIPLoginRestrictionFailed:
					return "ip login restriction failed";
				case k_EResultAccountLockedDown:
					return "account locked down";
				case k_EResultAccountLogonDeniedVerifiedEmailRequired:
					return "verified email required";
				case k_EResultNoMatchingURL:
					return "no matching url";
				case k_EResultBadResponse:
					return "bad response";
				case k_EResultRequirePasswordReEntry:
					return "require password re-entry";
				case k_EResultValueOutOfRange:
					return "value out of range";
				case k_EResultUnexpectedError:
					return "unexpected error";
				case k_EResultDisabled:
					return "disabled";
				case k_EResultInvalidCEGSubmission:
					return "invalid ceg submission";
				case k_EResultRestrictedDevice:
					return "restricted device";
				case k_EResultRegionLocked:
					return "region locked";
				case k_EResultRateLimitExceeded:
					return "rate limit exceeded";
				case k_EResultAccountLoginDeniedNeedTwoFactor:
					return "two factor required";
				case k_EResultItemDeleted:
					return "item deleted";
				case k_EResultAccountLoginDeniedThrottle:
					return "account login denied throttle";
				case k_EResultTwoFactorCodeMismatch:
					return "two factor code mismatch";
				case k_EResultTwoFactorActivationCodeMismatch:
					return "two factor activation code mismatch";
				case k_EResultAccountAssociatedToMultiplePartners:
					return "account associated to multiple partners";
				case k_EResultNotModified:
					return "not modified";
				case k_EResultNoMobileDevice:
					return "no mobile device";
				case k_EResultTimeNotSynced:
					return "time not synced";
				case k_EResultSmsCodeFailed:
					return "sms code failed";
				case k_EResultAccountLimitExceeded:
					return "account limit exceeded";
				case k_EResultAccountActivityLimitExceeded:
					return "account activity limit exceeded";
				case k_EResultPhoneActivityLimitExceeded:
					return "phone activity limit exceeded";
				case k_EResultRefundToWallet:
					return "refund to wallet";
				case k_EResultEmailSendFailure:
					return "email send failure";
				case k_EResultNotSettled:
					return "not settled";
				case k_EResultNeedCaptcha:
					return "need captcha";
				case k_EResultGSLTDenied:
					return "gslt denied";
				case k_EResultGSOwnerDenied:
					return "game server owner denied";
				case k_EResultInvalidItemType:
					return "invalid item type";
				case k_EResultIPBanned:
					return "ip banned";
				case k_EResultGSLTExpired:
					return "gslt expired";
				case k_EResultInsufficientFunds:
					return "insufficient funds";
				case k_EResultTooManyPending:
					return "too many pending";
				case k_EResultNoSiteLicensesFound:
					return "no site licenses found";
				case k_EResultWGNetworkSendExceeded:
					return "wg network send exceeded";
				case k_EResultAccountNotFriends:
					return "account not friends";
				case k_EResultLimitedUserAccount:
					return "limited user account";
				case k_EResultCantRemoveItem:
					return "can't remove item";
				case k_EResultAccountDeleted:
					return "account deleted";
				case k_EResultExistingUserCancelledLicense:
					return "existing user cancelled license";
				case k_EResultCommunityCooldown:
					return "community cooldown";
				case k_EResultNoLauncherSpecified:
					return "no launcher specified";
				case k_EResultMustAgreeToSSA:
					return "must agree to ssa";
				case k_EResultLauncherMigrated:
					return "launcher migrated";
				case k_EResultSteamRealmMismatch:
					return "steam realm mismatch";
				case k_EResultInvalidSignature:
					return "invalid signature";
				case k_EResultParseFailure:
					return "parse failure";
				case k_EResultNoVerifiedPhone:
					return "no verified phone";
				case k_EResultInsufficientBattery:
					return "insufficient battery";
				case k_EResultChargerRequired:
					return "charger required";
				case k_EResultCachedCredentialInvalid:
					return "cached credential invalid";
				case K_EResultPhoneNumberIsVOIP:
					return "phone number is voip";
				case k_EResultNotSupported:
					return "not supported";
				case k_EResultFamilySizeLimitExceeded:
					return "family size limit exceeded";
	#ifdef CAGE_USE_STEAM_SDK
				case k_EResultOfflineAppCacheInvalid:
					return "offline app cache invalid";
	#endif
			}
			return Stringizer() + "unknown code: " + r;
		}
	}

	namespace
	{
		const ConfigSint32 confDebugLogLevel("cage/steamsocks/logLevel", k_ESteamNetworkingSocketsDebugOutputType_Msg);
		const ConfigFloat confSimulatedPacketLoss("cage/steamsocks/simulatedPacketLoss", 0); // 0 .. 1
		const ConfigFloat confSimulatedPacketDelay("cage/steamsocks/simulatedPacketDelay", 0); // ms
		const ConfigUint32 confTimeoutInitial("cage/steamsocks/timeoutInitial", 15'000); // ms
		const ConfigUint32 confTimeoutConnected("cage/steamsocks/timeoutConnected", 30'000); // ms
		const ConfigUint32 confBufferSize("cage/steamsocks/bufferSize", 4 * 1024 * 1024); // bytes
		const ConfigUint32 confTransferRate("cage/steamsocks/transferRate", confBufferSize); // bytes/second
		const ConfigBool confDiscardLargeUnrealiableMessages("cage/steamsocks/discardLargeUnreliableMessages", true);

		constexpr uint32 LanesCount = 4;

		ISteamNetworkingSockets *sockets = nullptr;
		ISteamNetworkingUtils *utils = nullptr;

	#ifdef CAGE_DEBUG
		const char *connectionStateToString(ESteamNetworkingConnectionState s)
		{
			switch (s)
			{
				case k_ESteamNetworkingConnectionState_None:
					return "none";
				case k_ESteamNetworkingConnectionState_Connecting:
					return "connecting";
				case k_ESteamNetworkingConnectionState_FindingRoute:
					return "finding route";
				case k_ESteamNetworkingConnectionState_Connected:
					return "connected";
				case k_ESteamNetworkingConnectionState_ClosedByPeer:
					return "closed by peer";
				case k_ESteamNetworkingConnectionState_ProblemDetectedLocally:
					return "problem detected locally";
				case k_ESteamNetworkingConnectionState_FinWait:
					return "fin wait";
				case k_ESteamNetworkingConnectionState_Linger:
					return "linger";
				case k_ESteamNetworkingConnectionState_Dead:
					return "dead";
				default:
					CAGE_THROW_CRITICAL(Exception, "invalid steam networking connection state");
			}
		}
	#endif // CAGE_DEBUG

		void handleResult(EResult r)
		{
			switch (r)
			{
				case k_EResultNone:
				case k_EResultOK:
					return;
				default:
					break;
			}
			CAGE_LOG_THROW(Stringizer() + "steam sockets result: " + detail::steamResultToString(r));
			CAGE_THROW_ERROR(Exception, "steam sockets error");
		}

		void debugOutputHandler(ESteamNetworkingSocketsDebugOutputType nType, const char *pszMsg)
		{
			const cage::SeverityEnum level = [&]() -> cage::SeverityEnum
			{
				switch (nType)
				{
					default:
					case k_ESteamNetworkingSocketsDebugOutputType_None:
					case k_ESteamNetworkingSocketsDebugOutputType_Bug:
						return SeverityEnum::Critical;
					case k_ESteamNetworkingSocketsDebugOutputType_Error:
						return SeverityEnum::Error;
					case k_ESteamNetworkingSocketsDebugOutputType_Warning:
						return SeverityEnum::Warning;
					case k_ESteamNetworkingSocketsDebugOutputType_Important:
					case k_ESteamNetworkingSocketsDebugOutputType_Msg:
						return SeverityEnum::Info;
					case k_ESteamNetworkingSocketsDebugOutputType_Verbose:
					case k_ESteamNetworkingSocketsDebugOutputType_Debug:
					case k_ESteamNetworkingSocketsDebugOutputType_Everything:
						return SeverityEnum::Note;
				}
			}();
			CAGE_LOG(level, "steamsocks", pszMsg);
		}

	#if defined(CAGE_USE_STEAM_SDK)
		bool networkingAvailable(ESteamNetworkingAvailability a)
		{
			switch (a)
			{
				case k_ESteamNetworkingAvailability_Current:
					return true; // all is done
				case k_ESteamNetworkingAvailability_CannotTry:
					CAGE_THROW_ERROR(Exception, "failed to initialize steam sockets network authentication (cannot try)");
				case k_ESteamNetworkingAvailability_Failed:
					CAGE_THROW_ERROR(Exception, "failed to initialize steam sockets network authentication (failed)");
				case k_ESteamNetworkingAvailability_Previously:
					CAGE_THROW_ERROR(Exception, "failed to initialize steam sockets network authentication (previously)");
				default:
					return false;
			}
		}
	#endif

		void initialize(bool useAuth, bool useRelay)
		{
	#if defined(CAGE_USE_STEAM_SOCKETS)
			struct InitializerSockets
			{
				InitializerSockets()
				{
					privat::initializeAbslLogSink();
					SteamNetworkingSockets_SetServiceThreadInitCallback(+[]() { currentThreadName("steam sockets"); });
					SteamNetworkingErrMsg msg;
					if (!GameNetworkingSockets_Init(nullptr, msg))
					{
						CAGE_LOG_THROW(msg);
						CAGE_THROW_ERROR(Exception, "failed to initialize steam sockets networking library");
					}
				}
				~InitializerSockets() { GameNetworkingSockets_Kill(); }
			};
			static InitializerSockets initializerSockets;
	#endif

			if (!sockets)
			{
				CAGE_ASSERT(!utils);
				sockets = SteamNetworkingSockets();
				utils = SteamNetworkingUtils();
			}
			if (!sockets || !utils)
			{
				CAGE_LOG(SeverityEnum::Note, "steamsocks", Stringizer() + "sockets: " + sockets + ", utils: " + utils);
				CAGE_THROW_ERROR(Exception, "steam sockets api pointer is invalid");
			}
			CAGE_ASSERT(sockets);
			CAGE_ASSERT(utils);

			struct InitializerConfiguration
			{
				InitializerConfiguration()
				{
					utils->SetDebugOutputFunction((ESteamNetworkingSocketsDebugOutputType)(sint32)confDebugLogLevel, &debugOutputHandler);
					const float packetLoss = confSimulatedPacketLoss * 100;
					const sint32 packetDelay = (sint32)confSimulatedPacketDelay;
					if (packetLoss != 0 || packetDelay != 0)
						CAGE_LOG(SeverityEnum::Warning, "steamsocks", Stringizer() + "setting packet loss: " + packetLoss + " %, packet delay: " + packetDelay + " ms");
					utils->SetGlobalConfigValueFloat(k_ESteamNetworkingConfig_FakePacketLoss_Send, packetLoss);
					utils->SetGlobalConfigValueInt32(k_ESteamNetworkingConfig_FakePacketLag_Send, packetDelay);
					utils->SetGlobalConfigValueInt32(k_ESteamNetworkingConfig_IPLocalHost_AllowWithoutAuth, 1);
					utils->SetGlobalConfigValueInt32(k_ESteamNetworkingConfig_TimeoutInitial, confTimeoutInitial);
					utils->SetGlobalConfigValueInt32(k_ESteamNetworkingConfig_TimeoutConnected, confTimeoutConnected);
					utils->SetGlobalConfigValueInt32(k_ESteamNetworkingConfig_SendBufferSize, confBufferSize);
					utils->SetGlobalConfigValueInt32(k_ESteamNetworkingConfig_RecvBufferSize, confBufferSize);
					utils->SetGlobalConfigValueInt32(k_ESteamNetworkingConfig_RecvMaxMessageSize, 1 * 1024 * 1024);
					utils->SetGlobalConfigValueInt32(k_ESteamNetworkingConfig_RecvBufferMessages, 4'000);
					utils->SetGlobalConfigValueInt32(k_ESteamNetworkingConfig_SendRateMin, confTransferRate);
					utils->SetGlobalConfigValueInt32(k_ESteamNetworkingConfig_SendRateMax, confTransferRate);
				}
			};
			static InitializerConfiguration initializerConfiguration;

			if (useAuth)
			{
	#if defined(CAGE_USE_STEAM_SDK)
				struct InitializerAuthentication
				{
					InitializerAuthentication()
					{
						while (true)
						{
							ESteamNetworkingAvailability a = sockets->InitAuthentication();
							if (networkingAvailable(a))
								break;
							threadSleep(Time(5'000));
							SteamAPI_RunCallbacks();
							SteamGameServer_RunCallbacks();
						}
					}
				};
				static InitializerAuthentication initializerAuthentication;
	#endif
			}

			if (useRelay)
			{
	#if defined(CAGE_USE_STEAM_SDK)
				struct InitializerRelay
				{
					InitializerRelay()
					{
						utils->InitRelayNetworkAccess();
						while (true)
						{
							ESteamNetworkingAvailability a = utils->GetRelayNetworkStatus(nullptr);
							if (networkingAvailable(a))
								break;
							threadSleep(Time(5'000));
							SteamAPI_RunCallbacks();
							SteamGameServer_RunCallbacks();
						}
					}
				};
				static InitializerRelay initializerRelay;
	#else
				CAGE_THROW_CRITICAL(Exception, "steam relay network requires steam sdk");
	#endif
			}
		}

		void statusChangedCallback(SteamNetConnectionStatusChangedCallback_t *info);

		SteamNetworkingIPAddr parseAddress(const String &address, uint16 port)
		{
			auto al = privat::AddrList(address, port, AF_UNSPEC, SOCK_DGRAM, IPPROTO_UDP, 0);
			if (!al.valid())
			{
				CAGE_LOG_THROW(Stringizer() + "address: " + address);
				CAGE_THROW_ERROR(cage::Exception, "failed to convert address to ip");
			}
			SteamNetworkingIPAddr sa;
			if (al.family() == AF_INET6)
				sa.SetIPv6(endianness::change(al.address().getIp6()).data(), port);
			else
				sa.SetIPv4(*(uint32 *)al.address().getIp4().data(), port);
			return sa;
		}

		struct Test
		{
			bool testing()
			{
				if (!parseAddress("127.0.0.1", 1234).IsLocalHost())
					return false;
				if (!parseAddress("::1", 1234).IsLocalHost())
					return false;
				if (!parseAddress("localhost", 1234).IsLocalHost())
					return false;
				return true;
			}

			Test() { CAGE_ASSERT(testing()); }
		} testInstance;

		struct Data : public PointerRange<char>, private Immovable
		{
		private:
			SteamNetworkingMessage_t *msg = nullptr;

		public:
			Data(SteamNetworkingMessage_t *msg) : msg(msg)
			{
				CAGE_ASSERT(msg->m_cbSize >= sizeof(uint16));
				((PointerRange<char> &)*this) = { (char *)msg->m_pData + sizeof(uint16), (char *)msg->m_pData + msg->m_cbSize };
			}

			~Data()
			{
				if (msg)
					msg->Release();
			}
		};

		class SteamConnectionImpl : public SteamConnection
		{
		public:
			HSteamNetConnection sock = {};
			std::array<uint16, LanesCount> sendSequences = { 1, 1, 1, 1 }; // steam may discard reliable messages, eg. when send/recv buffer fills up, we need to detect it
			std::array<uint16, LanesCount> recvSequences = { 1, 1, 1, 1 };
			bool connected = false;
			bool disconnected = false;

			SteamConnectionImpl(const SteamNetworkingIPAddr sa)
			{
				CAGE_ASSERT(((uint64)this % 2) == 0);
				SteamNetworkingConfigValue_t cfg[2] = {};
				cfg[0].SetInt64(k_ESteamNetworkingConfig_ConnectionUserData, (sint64)this);
				cfg[1].SetPtr(k_ESteamNetworkingConfig_Callback_ConnectionStatusChanged, (void *)&statusChangedCallback);
				sock = sockets->ConnectByIPAddress(sa, array_size(cfg), cfg);
				if (sock == 0)
					CAGE_THROW_ERROR(Exception, "ConnectByIPAddress returned invalid socket");
				handleResult(sockets->ConfigureConnectionLanes(sock, LanesCount, nullptr, nullptr));
			}

			SteamConnectionImpl(uint64 steamId)
			{
				CAGE_ASSERT(((uint64)this % 2) == 0);
				SteamNetworkingConfigValue_t cfg[2] = {};
				cfg[0].SetInt64(k_ESteamNetworkingConfig_ConnectionUserData, (sint64)this);
				cfg[1].SetPtr(k_ESteamNetworkingConfig_Callback_ConnectionStatusChanged, (void *)&statusChangedCallback);
				SteamNetworkingIdentity id;
				id.SetSteamID64(steamId);
				{
					detail::OverrideBreakpoint ob; // this function often complains that the provided id was invalid, even if it works correctly
					sock = sockets->ConnectP2P(id, 0, array_size(cfg), cfg);
				}
				if (sock == 0)
					CAGE_THROW_ERROR(Exception, "ConnectP2P returned invalid socket");
				handleResult(sockets->ConfigureConnectionLanes(sock, LanesCount, nullptr, nullptr));
			}

			SteamConnectionImpl(HSteamNetConnection s) : sock(s)
			{
				CAGE_ASSERT(((uint64)this % 2) == 0);
				sockets->SetConnectionUserData(sock, (sint64)this);
				handleResult(sockets->AcceptConnection(sock));
				handleResult(sockets->ConfigureConnectionLanes(sock, LanesCount, nullptr, nullptr));
			}

			~SteamConnectionImpl()
			{
				CAGE_ASSERT(sockets);
				sockets->CloseConnection(sock, 0, nullptr, true);
			}

			Holder<PointerRange<char>> read(uint32 &channel, bool &reliable)
			{
				SteamNetworkingMessage_t *msg = nullptr;
				if (sockets->ReceiveMessagesOnConnection(sock, &msg, 1) != 1)
					return {};
				if (msg->m_cbSize < sizeof(uint16) || msg->m_idxLane >= LanesCount)
					return {}; // invalid message
				channel = msg->m_idxLane;
				reliable = msg->m_nFlags & k_nSteamNetworkingSend_Reliable;
				const uint16 seq = *(const uint16 *)msg->m_pData;
				if (reliable)
				{
					if (seq != recvSequences[channel]++)
					{
						disconnected = true;
						CAGE_THROW_ERROR(Exception, "detected discarded (reliable) message from steam sockets");
					}
				}
				else
				{
					CAGE_ASSERT(seq == 0);
				}
				return systemMemory().createImpl<PointerRange<char>, Data>(msg);
			}

			// the function SendMessages is different for CAGE_USE_STEAM_SOCKETS vs CAGE_USE_STEAM_SDK
			template<class T = decltype(sockets)>
			static sint64 socketSendMessages(SteamNetworkingMessage_t *msg)
			{
				int64 msgId = 0;
				auto s = static_cast<T>(sockets); // s is dependant type
				if constexpr (requires { s->SendMessages(1, &msg, nullptr, true); })
					s->SendMessages(1, &msg, &msgId, true);
				else
					s->SendMessages(1, &msg, &msgId);
				return msgId;
			}

			void write(PointerRange<const char> buffer, uint32 channel, bool reliable)
			{
				CAGE_ASSERT(!buffer.empty());
				CAGE_ASSERT(channel < LanesCount);

				// steam converts large unreliable messages to reliable
				// we prefer to discard them
				// see https://github.com/ValveSoftware/GameNetworkingSockets/issues/494
				static constexpr uintPtr UnreliableThreshold = 15 * 1100 - 100;
				if (!reliable && buffer.size() > UnreliableThreshold && confDiscardLargeUnrealiableMessages)
				{
					static bool logged = false;
					if (!logged)
					{
						logged = true;
						CAGE_LOG(SeverityEnum::Warning, "steamsocks", "discarding steam large unreliable message (this will be logged only once)");
					}
					return;
				}

				try
				{
					SteamNetworkingMessage_t *msg = utils->AllocateMessage(sizeof(uint16) + buffer.size());
					if (!msg)
						CAGE_THROW_ERROR(Exception, "failed to allocate new message for steam sockets");
					*(uint16 *)msg->m_pData = reliable ? sendSequences[channel]++ : 0;
					detail::memcpy((char *)msg->m_pData + sizeof(uint16), buffer.data(), buffer.size());
					msg->m_conn = sock;
					msg->m_idxLane = channel;
					msg->m_nFlags = reliable ? k_nSteamNetworkingSend_Reliable : 0;
					const sint64 msgId = socketSendMessages(msg);
					if (msgId > 0)
						return;
					const EResult res = (EResult)-msgId;
					handleResult(res);
				}
				catch (...)
				{
					if (reliable)
						disconnected = true;
					// do not Release the message, the method SendMessages has taken ownership of it
					throw;
				}
			}

			void update()
			{
				sockets->RunCallbacks();
				if (disconnected)
				{
					detail::OverrideBreakpoint ob;
					CAGE_THROW_ERROR(Disconnected, "connection closed");
				}
			}

			SteamStatistics statistics() const
			{
				SteamNetConnectionRealTimeStatus_t r = {};
				handleResult(sockets->GetConnectionRealTimeStatus(sock, &r, 0, nullptr));
				SteamStatistics s;
				s.sendingBytesPerSecond = r.m_flOutBytesPerSec;
				s.receivingBytesPerSecond = r.m_flInBytesPerSec;
				s.estimatedBandwidth = r.m_nSendRateBytesPerSecond;
				s.ping = (uint64)r.m_nPing * 1000;
				s.quality = r.m_flConnectionQualityLocal < r.m_flConnectionQualityRemote ? r.m_flConnectionQualityLocal : r.m_flConnectionQualityRemote;
				if (!valid(s.quality))
					s.quality = 0;
				s.quality = saturate(s.quality);
				return s;
			}
		};

		class SteamServerImpl : public SteamServer
		{
		public:
			std::array<HSteamListenSocket, 2> socks = {};
			ConcurrentQueue<Holder<SteamConnection>, std::vector> waiting;

			SteamServerImpl(const SteamServerCreateConfig &config)
			{
				CAGE_ASSERT(((uint64)this % 2) == 0);
				SteamNetworkingConfigValue_t cfg[2] = {};
				cfg[0].SetInt64(k_ESteamNetworkingConfig_ConnectionUserData, (sint64)(sint64(this) + 1));
				cfg[1].SetPtr(k_ESteamNetworkingConfig_Callback_ConnectionStatusChanged, (void *)&statusChangedCallback);
				if (config.listenNetwork)
				{
					CAGE_ASSERT(config.port > 1024);
					SteamNetworkingIPAddr sa = {};
					sa.m_port = config.port;
					socks[0] = sockets->CreateListenSocketIP(sa, array_size(cfg), cfg);
				}
				if (config.listenSteamRelay)
					socks[1] = sockets->CreateListenSocketP2P(0, array_size(cfg), cfg);
			}

			~SteamServerImpl()
			{
				CAGE_ASSERT(sockets);
				waiting.terminate();
				{
					Holder<SteamConnection> c;
					while (waiting.tryPop(c, true))
						c.clear();
				}
				for (auto &it : socks)
					sockets->CloseListenSocket(it);
			}

			Holder<SteamConnection> accept()
			{
				sockets->RunCallbacks();
				Holder<SteamConnection> c;
				waiting.tryPop(c);
				return c;
			}
		};

		SteamConnectionImpl *getConnection(sint64 v)
		{
			CAGE_ASSERT(v >= 0);
			if ((v % 2) == 0)
				return (SteamConnectionImpl *)v;
			return nullptr;
		}

		SteamServerImpl *getServer(sint64 v)
		{
			CAGE_ASSERT(v >= 0);
			if ((v % 2) == 1)
				return (SteamServerImpl *)(v - 1);
			return nullptr;
		}

		void statusChangedCallback(SteamNetConnectionStatusChangedCallback_t *info)
		{
			try
			{
				CAGE_LOG_DEBUG(SeverityEnum::Info, "steamsocks", Stringizer() + "connection " + info->m_info.m_szConnectionDescription + " transitions from: " + connectionStateToString(info->m_eOldState) + ", to: " + connectionStateToString(info->m_info.m_eState));
				if (info->m_info.m_hListenSocket && info->m_eOldState == k_ESteamNetworkingConnectionState_None)
				{
					CAGE_ASSERT(info->m_info.m_eState == k_ESteamNetworkingConnectionState_Connecting);
					if (SteamServerImpl *impl = getServer(info->m_info.m_nUserData))
					{
						try
						{
							impl->waiting.push(systemMemory().createImpl<SteamConnection, SteamConnectionImpl>(info->m_hConn));
						}
						catch (...) // either accepting the connection may fail, or the queue may have been terminated, and both is ignored
						{
							// nothing
						}
					}
					else
					{
						CAGE_LOG(SeverityEnum::Warning, "steamsocks", "ignoring prematurely attempted connection");
						sockets->CloseConnection(info->m_hConn, 0, nullptr, false);
					}
				}
				switch (info->m_info.m_eState)
				{
					case k_ESteamNetworkingConnectionState_Connected:
					{
						if (SteamConnectionImpl *impl = getConnection(info->m_info.m_nUserData))
							impl->connected = true;
						break;
					}
					case k_ESteamNetworkingConnectionState_ClosedByPeer:
					case k_ESteamNetworkingConnectionState_ProblemDetectedLocally:
					{
						CAGE_LOG_DEBUG(SeverityEnum::Info, "steamsocks", Stringizer() + "connection " + info->m_info.m_szConnectionDescription + " terminates with code: " + info->m_info.m_eEndReason + ", explanation: " + info->m_info.m_szEndDebug);
						if (SteamConnectionImpl *impl = getConnection(info->m_info.m_nUserData))
							impl->disconnected = true;
						break;
					}
					default:
						break;
				}
			}
			catch (...)
			{
				CAGE_LOG(SeverityEnum::Warning, "steamsocks", "unhandled exception in sockets callback");
				detail::logCurrentCaughtException();
			}
		}
	}

	Holder<PointerRange<char>> SteamConnection::read(uint32 &channel, bool &reliable)
	{
		SteamConnectionImpl *impl = (SteamConnectionImpl *)this;
		return impl->read(channel, reliable);
	}

	Holder<PointerRange<char>> SteamConnection::read()
	{
		uint32 channel;
		bool reliable;
		return read(channel, reliable);
	}

	void SteamConnection::write(PointerRange<const char> buffer, uint32 channel, bool reliable)
	{
		SteamConnectionImpl *impl = (SteamConnectionImpl *)this;
		impl->write(buffer, channel, reliable);
	}

	void SteamConnection::update()
	{
		SteamConnectionImpl *impl = (SteamConnectionImpl *)this;
		impl->update();
	}

	SteamStatistics SteamConnection::statistics() const
	{
		const SteamConnectionImpl *impl = (const SteamConnectionImpl *)this;
		return impl->statistics();
	}

	bool SteamConnection::established() const
	{
		const SteamConnectionImpl *impl = (const SteamConnectionImpl *)this;
		return impl->connected;
	}

	SteamRemoteInfo SteamConnection::remoteInfo() const
	{
		const SteamConnectionImpl *impl = (const SteamConnectionImpl *)this;
		SteamNetConnectionInfo_t info = {};
		if (!sockets->GetConnectionInfo(impl->sock, &info))
			CAGE_THROW_ERROR(Exception, "failed to read remote connection info");
		SteamRemoteInfo res;
		info.m_addrRemote.ToString(res.address.rawData(), res.address.MaxLength, false);
		res.address.rawLength() = detail::strlen(res.address.rawData());
		res.port = info.m_addrRemote.m_port;
		res.steamUserId = info.m_identityRemote.GetSteamID64();
		res.localhost = info.m_addrRemote.IsLocalHost();
		return res;
	}

	uint16 SteamServer::port() const
	{
		const SteamServerImpl *impl = (const SteamServerImpl *)this;
		SteamNetworkingIPAddr addr = {};
		if (!sockets->GetListenSocketAddress(impl->socks[0], &addr))
			CAGE_THROW_ERROR(Exception, "failed to read local server info");
		return addr.m_port;
	}

	Holder<SteamConnection> SteamServer::accept()
	{
		SteamServerImpl *impl = (SteamServerImpl *)this;
		return impl->accept();
	}

	Holder<SteamConnection> newSteamConnection(const String &address, uint16 port)
	{
		const SteamNetworkingIPAddr sa = parseAddress(address, port);
		initialize(!sa.IsLocalHost(), false);
		return systemMemory().createImpl<SteamConnection, SteamConnectionImpl>(sa);
	}

	Holder<SteamConnection> newSteamConnection(uint64 steamId)
	{
		initialize(true, true);
		return systemMemory().createImpl<SteamConnection, SteamConnectionImpl>(steamId);
	}

	Holder<SteamServer> newSteamServer(const SteamServerCreateConfig &config)
	{
		initialize(false, config.listenSteamRelay);
		return systemMemory().createImpl<SteamServer, SteamServerImpl>(config);
	}

	#ifdef CAGE_USE_STEAM_SDK
	void useSteamDedicatedServerApi()
	{
		CAGE_ASSERT(!sockets);
		CAGE_ASSERT(!utils);
		sockets = SteamGameServerNetworkingSockets();
		utils = SteamNetworkingUtils();
		CAGE_ASSERT(sockets);
		CAGE_ASSERT(utils);
		initialize(false, true);
	}
	#endif //  CAGE_USE_STEAM_SDK
}

#endif
