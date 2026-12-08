/* LcObexDataServer */
PROVIDE(_ZN16LcObexDataServer17GetObexHeaderInfoEiRK14ObexHeaderListR7WStringR6StringRm = 0xA118162F);
PROVIDE(_ZN16LcObexDataServer9OnConnectERK14ObexHeaderListh = 0xA11816BB);
PROVIDE(_ZN16LcObexDataServer12OnPutHeadersERK14ObexHeaderList = 0xA11817C9);
PROVIDE(_ZN16LcObexDataServer12OnGetHeadersERK14ObexHeaderList = 0xA1181B6F);
PROVIDE(_ZN16LcObexDataServer9OnSetPathERK14ObexHeaderListh = 0xA1181E63);
PROVIDE(_ZN16LcObexDataServer8OnDeleteEv = 0xA1181FBF);
PROVIDE(_ZN16LcObexDataServer15OnDataAvailableEv = 0xA1182031);
PROVIDE(_ZN16LcObexDataServer15OnDataRequestedEv = 0xA11820F3);
PROVIDE(_ZN16LcObexDataServer13OnPutCompleteE10ObexResult = 0xA118218B);

/* LcObexApp */
PROVIDE(_ZN9LcObexApp11GetInstanceEv = 0xA0FB1A35);
PROVIDE(_ZN9LcObexApp24PcResponseToRemoteDeviceERKm = 0xA0FB30BB);
PROVIDE(_ZN9LcObexApp18PcGetMyStuffObjectEv = 0xA0FB7389);
PROVIDE(_ZN9LcObexApp20PcPutDataMsgReceivedERK13LcObexPutInfo = 0xA0FB62D5);
PROVIDE(_ZN9LcObexApp19PcPutDelMsgReceivedERK13LcObexPutInfo = 0xA0FB6639);
PROVIDE(_ZN9LcObexApp24PcPutDataCompMsgReceivedEv = 0xA0FB697D);
PROVIDE(_ZN9LcObexApp20PcPutCompMsgReceivedERK10ObexResult = 0xA0FB6A89);
PROVIDE(_ZN9LcObexApp21PcXMLFolderEncProcessEPt = 0xA0FB755F);
PROVIDE(lcobex_xml_buffer = 0xB1E09050);

/* LcObexPC*Msg */
PROVIDE(_ZN18LcObexPCSetPathMsgC1EP9LcObexAppRK17LcObexSetPathInfo = 0xA118FA0D);
PROVIDE(_ZN18LcObexPCSetPathMsgD1Ev = 0xA118FA2D);
PROVIDE(_ZN20LcObexPCPutHeaderMsgC1EP9LcObexAppRK13LcObexPutInfo = 0xA118FA9F);
PROVIDE(_ZN20LcObexPCPutHeaderMsgD1Ev = 0xA118FABB);
PROVIDE(_ZN18LcObexPCPutDataMsgC1EP9LcObexAppRK13LcObexPutInfo = 0xA118FB2F);
PROVIDE(_ZN18LcObexPCPutDataMsgD1Ev = 0xA118FB51);
PROVIDE(_ZN17LcObexPCPutDelMsgC1EP9LcObexAppRK13LcObexPutInfo = 0xA118FBD1);
PROVIDE(_ZN17LcObexPCPutDelMsgD1Ev = 0xA118FBF3);
PROVIDE(_ZN20LcObexPCGetHeaderMsgC1EP9LcObexAppRK13LcObexGetInfo = 0xA118FDFF);
PROVIDE(_ZN20LcObexPCGetHeaderMsgD1Ev = 0xA118FE1B);
PROVIDE(_ZN18LcObexPCDataReqMsgC1EP9LcObexAppRK13LcObexGetInfo = 0xA118FE8D);
PROVIDE(_ZN18LcObexPCDataReqMsgD1Ev = 0xA118FEBF);

/* BtObexImpl */
PROVIDE(_ZN10BtObexImpl11GetInstanceEv = 0xA0EAEF03);
PROVIDE(_ZN10BtObexImpl17RegisterSdpRecordEt = 0xA0EBEE0D);

/* BT stack */
PROVIDE(obex_handles = 0xB0948420);
PROVIDE(goep_connections = 0xB0A4C3D8);
PROVIDE(goep_config = 0xB1DA61E8);
