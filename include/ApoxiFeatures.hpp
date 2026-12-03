#if !defined(Apoxi_ApoxiFeatures_hpp)
#define Apoxi_ApoxiFeatures_hpp

// Component: bit-field word @+8 (m_delete_on_cleanup, m_parent_area);
// DrawableObject::m_parent_area and Set/GetParentArea removed.
// Headers: Gui/Component.hpp, Gui/DrawableObject.hpp.
// Found: VENUS_V1_2.10.27 (705p Component ctor a0f80ed8, DrawableObject ctor a0f50490).
// Confirmed: SON80_V1_2.10.15, SON80_V1_2.10.15.26, GEMSTONE15_V2.15.1.
// Not in: LEOPARD_V3_2.3.19.9.
#if !defined(APOXI_HAS_COMPONENT_FLAGS) || (APOXI_HAS_COMPONENT_FLAGS != 0 && APOXI_HAS_COMPONENT_FLAGS != 1)
#error "APOXI_HAS_COMPONENT_FLAGS must be defined as 0 or 1"
#endif

// CloseWindowAction: INT m_exit_code @+0x2c, passed to Window::Close().
// Headers: Gui/CloseWindowAction.hpp.
// Found: VENUS_V1_2.10.27 (705p Execute a119606e).
// Confirmed: SON80_V1_2.10.15, SON80_V1_2.10.15.26, GEMSTONE15_V2.15.1.
// Not in: LEOPARD_V3_2.3.19.9.
#if !defined(APOXI_HAS_CLOSE_WINDOW_EXIT_CODE) || (APOXI_HAS_CLOSE_WINDOW_EXIT_CODE != 0 && APOXI_HAS_CLOSE_WINDOW_EXIT_CODE != 1)
#error "APOXI_HAS_CLOSE_WINDOW_EXIT_CODE must be defined as 0 or 1"
#endif

// MessageMapContainer<T>: ExecutionContext* m_context between m_dispatcher and m_msg_map;
// Init(dispatcher, msg_map, context); Register/Unregister use the stored context.
// Headers: Kernel/MessageMap.hpp.
// Found: VENUS_V1_2.10.27 (705p Init a0f0cae4, Register a0f0caec).
// Confirmed: SON80_V1_2.10.15, SON80_V1_2.10.15.26, GEMSTONE15_V2.15.1.
// Not in: LEOPARD_V3_2.3.19.9.
#if !defined(APOXI_HAS_MESSAGE_MAP_CONTEXT) || (APOXI_HAS_MESSAGE_MAP_CONTEXT != 0 && APOXI_HAS_MESSAGE_MAP_CONTEXT != 1)
#error "APOXI_HAS_MESSAGE_MAP_CONTEXT must be defined as 0 or 1"
#endif

// StorageDevice: nested MediaNotificationTcc @+0x18 (ThreadContextConsumer, owner, media flag).
// Headers: Afs/Rfs/StorageDevice.hpp, Kernel/ThreadContextConsumer.hpp.
// Found: VENUS_V1_2.10.27 (705p StorageDevice ctor a0e5a9b0, Tcc ctor a0e5a994).
// Confirmed: SON80_V1_2.10.15, SON80_V1_2.10.15.26, GEMSTONE15_V2.15.1.
// RTTI present (layout not checked): VENUS_V1_2.10.26, MERCURY_V1_2.10.38, GAIA_V1_02.10.42,
// 2.13.0, TIME_02.18.37.
// Not in: LEOPARD_V3_2.3.19.9.
#if !defined(APOXI_HAS_MEDIA_NOTIFICATION_TCC) || (APOXI_HAS_MEDIA_NOTIFICATION_TCC != 0 && APOXI_HAS_MEDIA_NOTIFICATION_TCC != 1)
#error "APOXI_HAS_MEDIA_NOTIFICATION_TCC must be defined as 0 or 1"
#endif

// ObexDataServer: UINT32 m_buffer_read_pos after m_data_progress, BOOLEAN m_more_data after
// m_is_event_handled; AcceptData/ProvideData take BOOLEAN more_data (chunked transfer).
// Headers: Obex/ObexDataServer.hpp.
// Found: VENUS_V1_2.10.27 (705p AcceptData a118bff8, ProvideData a118c080).
// Confirmed: SON80_V1_2.10.15, SON80_V1_2.10.15.26, GEMSTONE15_V2.15.1.
// Not in: LEOPARD_V3_2.3.19.9.
#if !defined(APOXI_HAS_OBEX_MORE_DATA) || (APOXI_HAS_OBEX_MORE_DATA != 0 && APOXI_HAS_OBEX_MORE_DATA != 1)
#error "APOXI_HAS_OBEX_MORE_DATA must be defined as 0 or 1"
#endif

// ImageBox: INT m_decoded_frame_count after m_frame_count.
// Headers: Gui/ImageBox.hpp.
// Found: VENUS_V1_2.10.27 (705p OnMessage a0fd463c, InitProperties a0fd346c).
// Confirmed: VENUS_V1_2.10.26, MERCURY_V1_2.10.38, GAIA_V1_02.10.42.
// Not in: SON80_V1_2.10.15, SON80_V1_2.10.15.26, 2.13.0, GEMSTONE15_V2.15.1, LEOPARD_V3_2.3.19.9.
#if !defined(APOXI_HAS_IMAGEBOX_DECODED_FRAME_COUNT) || (APOXI_HAS_IMAGEBOX_DECODED_FRAME_COUNT != 0 && APOXI_HAS_IMAGEBOX_DECODED_FRAME_COUNT != 1)
#error "APOXI_HAS_IMAGEBOX_DECODED_FRAME_COUNT must be defined as 0 or 1"
#endif

#endif  // Apoxi_ApoxiFeatures_hpp
