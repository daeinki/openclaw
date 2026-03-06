# openclaw-cpp/src/CMakeLists.txt
# Builds the core openclaw_core static library.

# ── Collect sources ───────────────────────────────────────────────────────────
# Root-level translation units
set(OPENCLAW_CORE_SOURCES
    version.cpp
    globals.cpp
    logger.cpp
    logging.cpp
    runtime.cpp
    utils.cpp
    # infra/
    infra/env.cpp
    infra/errors.cpp
    infra/is-main.cpp
    infra/ports.cpp
    infra/binaries.cpp
    infra/dotenv.cpp
    infra/home-dir.cpp
    infra/runtime-guard.cpp
    infra/warning-filter.cpp
    # cli/
    cli/argv.cpp
    cli/program.cpp
    # config/
    config/io.cpp
    config/paths.cpp
    config/types.cpp
    config/validation.cpp
    config/sessions.cpp
    # logging/
    logging/logger.cpp
    logging/subsystem.cpp
    logging/redact.cpp
    # terminal/
    terminal/table.cpp
    terminal/theme.cpp
    # process/
    process/exec.cpp
    process/child-process-bridge.cpp
    # utils/
    utils/boolean.cpp
    # channels/
    channels/types.cpp
    channels/routing.cpp
    # routing/
    routing/routing.cpp
    # auto-reply/
    auto-reply/reply.cpp
    auto-reply/templating.cpp
    # hooks/
    hooks/hooks.cpp
    # sessions/
    sessions/sessions.cpp
    # secrets/
    secrets/secrets.cpp
    # memory/
    memory/memory.cpp
    # providers/
    providers/types.cpp
    # gateway/
    gateway/gateway.cpp
    gateway/server.cpp
    # daemon/
    daemon/runtime.cpp
    # pairing/
    pairing/pairing.cpp
    # i18n/
    i18n/i18n.cpp
    # types/
    types/types.cpp
)

# Messaging channel stubs (each maps to its own channel extension).
set(OPENCLAW_CHANNEL_SOURCES
    telegram/channel.cpp
    slack/channel.cpp
    discord/channel.cpp
    signal/channel.cpp
    web/channel.cpp
    whatsapp/whatsapp.cpp
    imessage/imessage.cpp
)

# Command handlers (stubs).
set(OPENCLAW_COMMAND_SOURCES
    commands/agent.cpp
    commands/agents.cpp
    commands/channels.cpp
    commands/configure.cpp
    commands/dashboard.cpp
    commands/doctor.cpp
    commands/gateway-status.cpp
    commands/health.cpp
    commands/message.cpp
    commands/models.cpp
    commands/onboard.cpp
    commands/reset.cpp
    commands/sandbox.cpp
    commands/sessions.cpp
    commands/setup.cpp
    commands/status.cpp
)

# ACP (Agent Control Protocol) stubs.
set(OPENCLAW_ACP_SOURCES
    acp/client.cpp
    acp/server.cpp
    acp/session.cpp
    acp/translator.cpp
    acp/policy.cpp
    acp/types.cpp
)

# Agent stubs.
set(OPENCLAW_AGENT_SOURCES
    agents/auth-profiles.cpp
    agents/agent-paths.cpp
    agents/agent-scope.cpp
    agents/apply-patch.cpp
)

# Media / TTS stubs.
set(OPENCLAW_MEDIA_SOURCES
    media/media.cpp
    tts/tts.cpp
)

# ── Library target ────────────────────────────────────────────────────────────
add_library(openclaw_core STATIC
    ${OPENCLAW_CORE_SOURCES}
    ${OPENCLAW_CHANNEL_SOURCES}
    ${OPENCLAW_COMMAND_SOURCES}
    ${OPENCLAW_ACP_SOURCES}
    ${OPENCLAW_AGENT_SOURCES}
    ${OPENCLAW_MEDIA_SOURCES}
)

target_include_directories(openclaw_core
    PUBLIC  ${CMAKE_CURRENT_SOURCE_DIR}
    PRIVATE ${CMAKE_SOURCE_DIR}/third_party
)

target_link_libraries(openclaw_core
    PUBLIC  third_party::json
            third_party::cli11
            third_party::httplib
)

# Enable C++20 features.
target_compile_features(openclaw_core PUBLIC cxx_std_20)

# Compiler warnings.
if(MSVC)
    target_compile_options(openclaw_core PRIVATE /W4 /WX)
else()
    target_compile_options(openclaw_core PRIVATE
        -Wall -Wextra -Wpedantic
        -Wno-unused-parameter   # Many stubs have unused params intentionally.
    )
endif()

# Platform threading.
find_package(Threads REQUIRED)
target_link_libraries(openclaw_core PUBLIC Threads::Threads)
