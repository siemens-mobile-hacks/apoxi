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

/* My Stuff */
PROVIDE(_ZN6MsFileC1Ei = 0xA09B1C09);
PROVIDE(_ZN6MsFileD1Ev = 0xA09B1C43);
PROVIDE(_ZN6MsFile4OpenEti = 0xA09B4D11);
PROVIDE(_ZN6MsFile7GetInfoER10MsFileInfo = 0xA09B4C9F);
PROVIDE(_ZN6MsFile5WriteEPKvmm = 0xA09B34E7);
PROVIDE(_ZN6MsFile5CloseEv = 0xA09B3469);
PROVIDE(_ZN6MsFile13GetFolderNameEtPwP10MsDateTime = 0xA09B654D);
PROVIDE(_ZN6MsFile12CreateFolderERtPKwi = 0xA09B6349);
PROVIDE(_ZN6MsFile12DeleteFolderEt = 0xA09B66EF);
PROVIDE(_ZN6MsFile15CreateThumbnailEP7BinDataiit = 0xA09B36EB);
PROVIDE(_Z15MsGetSubfoldersiPtmRmi = 0xA09B6ECB);
PROVIDE(_Z10MsGetFilesiPtmRmi = 0xA09B0FFF);
PROVIDE(_ZN12PFileBinData14CreateInstanceEit = 0xA09B70BB);
PROVIDE(MyStuffServiceGuid = 0xA0BE684C);
PROVIDE(_ZTV22MyStuffDeleteFileInput = 0xA0D403B4);
PROVIDE(_ZN22MyStuffDeleteFileInputD1Ev = 0xA0B980E9);
PROVIDE(_ZN22MyStuffDeleteFileInputD2Ev = 0xA0B980E9);

/* FFS */
PROVIDE(FFS_get_used_space_by_type = 0xA0536D04);
PROVIDE(FFS_get_free_space_by_type = 0xA0536F04);

/* MMI */
PROVIDE(_Z12FitImageSizePK5ImagePsS2_ = 0xA0924645);
PROVIDE(_Z22IsLocaleFeatureEnabledj = 0xA081A199);

/* BT stack */
PROVIDE(obex_handles = 0xB0197440);
PROVIDE(goep_connections = 0xB019C708);
PROVIDE(bt_platform_pool = 0xB0056840);
PROVIDE(bt_lp_param_defaults = 0xA1FFF260);
