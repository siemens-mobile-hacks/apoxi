/* LcObexDataServer */
PROVIDE(_ZN16LcObexDataServer17GetObexHeaderInfoEiRK14ObexHeaderListR7WStringR6StringRm = 0xA09BC875);
PROVIDE(_ZN16LcObexDataServer10ChangeToIdE7WStringhPt = 0xA09BCFED);
PROVIDE(_ZN16LcObexDataServer9OnConnectERK14ObexHeaderListh = 0xA09BC901);
PROVIDE(_ZN16LcObexDataServer12OnPutHeadersERK14ObexHeaderList = 0xA09BCA0F);
PROVIDE(_ZN16LcObexDataServer12OnGetHeadersERK14ObexHeaderList = 0xA09BCDE7);
PROVIDE(_ZN16LcObexDataServer9OnSetPathERK14ObexHeaderListh = 0xA09BD0A3);
PROVIDE(_ZN16LcObexDataServer8OnDeleteEv = 0xA09BD1F7);
PROVIDE(_ZN16LcObexDataServer15OnDataAvailableEv = 0xA09BD26B);
PROVIDE(_ZN16LcObexDataServer15OnDataRequestedEv = 0xA09BD32B);
PROVIDE(_ZN16LcObexDataServer13OnPutCompleteE10ObexResult = 0xA09BD4C5);

/* LcObexApp */
PROVIDE(_ZN9LcObexApp11GetInstanceEv = 0xA08CB965);
PROVIDE(_ZN9LcObexApp24PcResponseToRemoteDeviceERKm = 0xA08CBECB);
PROVIDE(_ZN9LcObexApp18PcGetMyStuffObjectEv = 0xA08CE65B);
PROVIDE(_ZN9LcObexApp20PcPutDataMsgReceivedERK13LcObexPutInfo = 0xA08CDE97);
PROVIDE(_ZN9LcObexApp19PcPutDelMsgReceivedERK13LcObexPutInfo = 0xA08CE059);
PROVIDE(_ZN9LcObexApp24PcPutDataCompMsgReceivedEv = 0xA08CE463);
PROVIDE(_ZN9LcObexApp20PcPutCompMsgReceivedERK10ObexResult = 0xA08CE4B3);
PROVIDE(_ZN9LcObexApp21PcXMLFolderEncProcessEPt = 0xA08CE831);
PROVIDE(lcobex_xml_buffer = 0xB0C02088);

/* LcObexPC*Msg */
PROVIDE(_ZN18LcObexPCSetPathMsgC1EP9LcObexAppRK17LcObexSetPathInfo = 0xA0A6C6F3);
PROVIDE(_ZN18LcObexPCSetPathMsgD1Ev = 0xA0A6C719);
PROVIDE(_ZN20LcObexPCPutHeaderMsgC1EP9LcObexAppRK13LcObexPutInfo = 0xA0A6C77F);
PROVIDE(_ZN20LcObexPCPutHeaderMsgD1Ev = 0xA0A6C7A1);
PROVIDE(_ZN18LcObexPCPutDataMsgC1EP9LcObexAppRK13LcObexPutInfo = 0xA0A6C809);
PROVIDE(_ZN18LcObexPCPutDataMsgD1Ev = 0xA0A6C831);
PROVIDE(_ZN17LcObexPCPutDelMsgC1EP9LcObexAppRK13LcObexPutInfo = 0xA0A6C8A1);
PROVIDE(_ZN17LcObexPCPutDelMsgD1Ev = 0xA0A6C8C9);
PROVIDE(_ZN20LcObexPCGetHeaderMsgC1EP9LcObexAppRK13LcObexGetInfo = 0xA0A6CA9D);
PROVIDE(_ZN20LcObexPCGetHeaderMsgD1Ev = 0xA0A6CABF);
PROVIDE(_ZN18LcObexPCDataReqMsgC1EP9LcObexAppRK13LcObexGetInfo = 0xA0A6CB27);
PROVIDE(_ZN18LcObexPCDataReqMsgD1Ev = 0xA0A6CB5D);

/* BtObexImpl */
PROVIDE(_ZN10BtObexImpl11GetInstanceEv = 0xA0B0BCCF);
PROVIDE(_ZN10BtObexImpl17RegisterSdpRecordEt = 0xA0B548E1);

/* BT stack */
PROVIDE(obex_handles = 0xB0197440);
PROVIDE(goep_connections = 0xB019C708);
PROVIDE(goep_config = 0xB020D5F4);
