# Pudgikkgram Desktop feature plan

This document tracks the Desktop-only feature work for Pudgikkgram (Telegram Desktop, C++/Qt).

## Current implementation in this branch

- The Pudgikkgram Hub contains locally persisted preference switches.
- Preferences are stored through `Core::Settings::writePref` / `readPref`, so they survive application restarts.
- The Hub explicitly labels these as preferences only. A switch must not be presented as an implemented feature until its behavior is connected and tested.

Preference keys currently reserved:

- `pudgikkgram.ghost_mode.enabled`
- `pudgikkgram.ghost_mode.read_status`
- `pudgikkgram.ghost_mode.send_activity`
- `pudgikkgram.ghost_mode.online_status`
- `pudgikkgram.history.keep_deleted`
- `pudgikkgram.history.edit_versions`
- `pudgikkgram.media.disable_autoplay`
- `pudgikkgram.content.hide_sponsored`
- `pudgikkgram.filters.enabled`
- `pudgikkgram.security.app_lock`

## Implementation phases

### 1. Privacy and Ghost Mode

- Build a central preference model and per-peer overrides.
- Keep separate defaults/overrides for private chats, groups, and channels.
- Investigate Telegram Desktop update/send-action/read-history flows before changing protocol behavior.
- Implement only behaviors that can be honored by the current MTProto layer; do not claim server-side invisibility where Telegram does not support it.
- Add a visible Hub/header state indicator only after the master switch controls real behavior.

### 2. Anti-delete and edit history

- Capture message content and metadata before local history items are removed or replaced.
- Store snapshots locally with peer ID, message ID, sender, media metadata, event type, and event timestamp.
- Render deleted-message placeholders in their original chat position.
- Store every observed edited version, subject to what the client actually received.
- Add bounded storage, per-chat/date cleanup, and backup/restore.
- Do not capture or retain one-time/ephemeral media or bypass self-destruct protections.

### 3. Chat and media improvements

- Disable autoplay using the existing media/player preferences where possible.
- Add navigation by date/message ID and richer message metadata.
- Reuse existing media playback controls for speed changes.
- Respect server-side upload/download limits and the user's chosen quality.

### 4. Filters and content controls

- Add local-only word/regex and sender filters.
- Make filtering reversible and avoid deleting messages from Telegram history.
- Hide selected service-message presentation only; preserve underlying data.

### 5. Appearance and desktop workflow

- Add custom themes, fonts, icon selection, portable packaging documentation, and configurable shortcuts.
- Treat account limits, notification delivery, and Premium-gated features as server/client constraints rather than promising unlimited access.

### 6. Security and network

- Add a local app lock with secure password handling and OS-supported credential storage where available.
- Add privacy-safe UI options for hiding the phone number during screen sharing.
- Reuse Telegram Desktop's existing proxy configuration rather than implementing a second transport stack.

## Desktop scope and safety boundaries

- This repository is a Windows/Linux/macOS Telegram Desktop C++/Qt client, not an Android/exteraGram client. Android-only APIs, Material You, Android biometric APIs, and Android launcher behavior are out of scope.
- Do not bypass protected-content restrictions, secret-chat screenshot protections, one-time media, or server-enforced forwarding restrictions.
- Never promise read/story/online invisibility without confirming the exact protocol behavior. Telegram may still receive or infer activity through other requests.
- Local preference switches are not feature implementations. Update their descriptions only after the corresponding behavior is implemented and tested.
- Keep work on the feature branch until a build and regression checks pass.
