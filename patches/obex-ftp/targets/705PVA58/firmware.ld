/* LcObexDataServer */
PROVIDE(_ZN16LcObexDataServer17GetObexHeaderInfoEiRK14ObexHeaderListR7WStringR6StringRm = 0xA11815FB);
PROVIDE(_ZN16LcObexDataServer9OnConnectERK14ObexHeaderListh = 0xA1181687);
PROVIDE(_ZN16LcObexDataServer12OnPutHeadersERK14ObexHeaderList = 0xA1181795);
PROVIDE(_ZN16LcObexDataServer12OnGetHeadersERK14ObexHeaderList = 0xA1181B3B);
PROVIDE(_ZN16LcObexDataServer9OnSetPathERK14ObexHeaderListh = 0xA1181E2F);
PROVIDE(_ZN16LcObexDataServer8OnDeleteEv = 0xA1181F8B);
PROVIDE(_ZN16LcObexDataServer15OnDataAvailableEv = 0xA1181FFD);
PROVIDE(_ZN16LcObexDataServer15OnDataRequestedEv = 0xA11820BF);
PROVIDE(_ZN16LcObexDataServer13OnPutCompleteE10ObexResult = 0xA1182157);

/* LcObexApp */
PROVIDE(_ZN9LcObexApp11GetInstanceEv = 0xA0FB1A01);
PROVIDE(_ZN9LcObexApp24PcResponseToRemoteDeviceERKm = 0xA0FB3087);
PROVIDE(_ZN9LcObexApp18PcGetMyStuffObjectEv = 0xA0FB7355);
PROVIDE(_ZN9LcObexApp20PcPutDataMsgReceivedERK13LcObexPutInfo = 0xA0FB62A1);
PROVIDE(_ZN9LcObexApp19PcPutDelMsgReceivedERK13LcObexPutInfo = 0xA0FB6605);
PROVIDE(_ZN9LcObexApp24PcPutDataCompMsgReceivedEv = 0xA0FB6949);
PROVIDE(_ZN9LcObexApp20PcPutCompMsgReceivedERK10ObexResult = 0xA0FB6A55);
PROVIDE(_ZN9LcObexApp21PcXMLFolderEncProcessEPt = 0xA0FB752B);
PROVIDE(lcobex_xml_buffer = 0xB1E09050);

/* LcObexPC*Msg */
PROVIDE(_ZN18LcObexPCSetPathMsgC1EP9LcObexAppRK17LcObexSetPathInfo = 0xA118F9D9);
PROVIDE(_ZN18LcObexPCSetPathMsgD1Ev = 0xA118F9F9);
PROVIDE(_ZN20LcObexPCPutHeaderMsgC1EP9LcObexAppRK13LcObexPutInfo = 0xA118FA6B);
PROVIDE(_ZN20LcObexPCPutHeaderMsgD1Ev = 0xA118FA87);
PROVIDE(_ZN18LcObexPCPutDataMsgC1EP9LcObexAppRK13LcObexPutInfo = 0xA118FAFB);
PROVIDE(_ZN18LcObexPCPutDataMsgD1Ev = 0xA118FB1D);
PROVIDE(_ZN17LcObexPCPutDelMsgC1EP9LcObexAppRK13LcObexPutInfo = 0xA118FB9D);
PROVIDE(_ZN17LcObexPCPutDelMsgD1Ev = 0xA118FBBF);
PROVIDE(_ZN20LcObexPCGetHeaderMsgC1EP9LcObexAppRK13LcObexGetInfo = 0xA118FDCB);
PROVIDE(_ZN20LcObexPCGetHeaderMsgD1Ev = 0xA118FDE7);
PROVIDE(_ZN18LcObexPCDataReqMsgC1EP9LcObexAppRK13LcObexGetInfo = 0xA118FE59);
PROVIDE(_ZN18LcObexPCDataReqMsgD1Ev = 0xA118FE8B);

/* BtObexImpl */
PROVIDE(_ZN10BtObexImpl11GetInstanceEv = 0xA0EAEECF);
PROVIDE(_ZN10BtObexImpl17RegisterSdpRecordEt = 0xA0EBEDD9);

/* BT stack */
PROVIDE(obex_handles = 0xB0948420);
PROVIDE(goep_connections = 0xB0A4C3D8);
PROVIDE(goep_config = 0xB1DA61E8);
