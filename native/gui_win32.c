// BloodDesk Native Windows Desktop GUI (v1.0.0 — Darkroom Editorial Craft).
// Pure Win32 C11 + ClearType + 32-bit anti-aliased DIB — zero Electron/Flutter/WebView2.
// Features: Always-on 4G/5G Internet QR + Tailscale P2P auto-detect, 60/120 FPS toggle,
// AnyDesk-style Persistent Unattended Password (salted SHA-256) + Auto-Start with Windows,
// and full 8-language localization (ES, EN, FR, DE, PT, IT, JA, ZH).

#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <bcrypt.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include <math.h>

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#ifndef DWMWA_BORDER_COLOR
#define DWMWA_BORDER_COLOR 34
#endif
#ifndef DWMWA_CAPTION_COLOR
#define DWMWA_CAPTION_COLOR 35
#endif
#ifndef DWMWA_TEXT_COLOR
#define DWMWA_TEXT_COLOR 36
#endif

// ---- Quiet Obsidian Graphite Ramp + Single Blood Crimson Accent (unslop darkroom craft) ----
#define C_BG          0x0B0C0Eu
#define C_SIDEBAR     0x111216u
#define C_SURFACE     0x171920u
#define C_SURFACE_HI  0x1E2029u
#define C_SURFACE_PR  0x252833u
#define C_BORDER      0x21232Cu
#define C_BORDER_HI   0x323644u
#define C_FOCUS       0x9E1934u
#define C_TEXT        0xF2F3F5u
#define C_SEC         0x9B9FABu
#define C_MUTED       0x666A77u
#define C_CRIMSON     0xD9143Au
#define C_CRIMSON_HI  0xEC2249u
#define C_CRIMSON_PR  0xB30E2Eu
#define C_EMERALD     0x22C55Eu
#define C_AMBER       0xEAB308u

#define ID_EDIT_REMOTE  1001
#define ID_EDIT_PASS    1002
#define ID_EDIT_RENAME  1003
#define ID_EDIT_RELAY   1004
#define ID_TIMER_POLL   2001
#define MAX_RECENTS     64
#define WM_CF_READY          (WM_USER + 1)
#define WM_WAN_LIVE          (WM_USER + 2)
#define WM_UPD_READY         (WM_USER + 3)
#define WM_UPD_DONE          (WM_USER + 4)
#define WM_UPD_STOP_CHILDREN (WM_USER + 5)

#define BD_CUR_VERSION  "3.5.1"
#define BD_REPO_SLUG    "Dafenxz0/blooddesk"

extern int32_t bd_win_list_windows(uint8_t *dst, size_t cap);

// ==================== 8-LANGUAGE I18N TABLE (ES, EN, FR, DE, PT, IT, JA, ZH) ====================
enum {
    L_ES = 0, L_EN, L_FR, L_DE, L_PT, L_IT, L_JA, L_ZH, LANG_COUNT
};

typedef struct {
    const char *code;
    const char *st_session;
    const char *st_online;
    const char *st_ts;
    const char *st_conn;
    const char *st_ready;
    const char *qr_loading;
    const char *scan_hint;
    const char *copy_code;
    const char *new_pin;
    const char *connect_title;
    const char *connect_ph;
    const char *connect_btn;
    const char *unatt_title;
    const char *unatt_active;
    const char *unatt_off;
    const char *pass_ph;
    const char *save_btn;
    const char *clear_btn;
    const char *autostart_lbl;
    const char *recents_title;
    const char *recents_empty;
    const char *open_web;
    const char *copy_link;
    const char *copy_ts;
    const char *t_code_copied;
    const char *t_id_copied;
    const char *t_pin_updated;
    const char *t_link_copied;
    const char *t_ts_copied;
    const char *t_paste_code;
    const char *t_opening;
    const char *t_pass_saved;
    const char *t_pass_cleared;
    const char *t_pass_short;
    const char *t_auto_on;
    const char *t_auto_off;
    const char *t_fps_set;
    const char *remote_pc;
    const char *rename_ph;
    const char *t_name_saved;
    const char *upd_btn;
    const char *upd_busy;
    const char *t_upd_fail;
    const char *src_lbl;
    const char *full_screen;
    const char *relay_lbl;
    const char *relay_ph;
    const char *t_relay_saved;
    const char *t_relay_cleared;
    const char *t_no_relay;
    const char *t_relay_fail;
} LangPack;

static const LangPack LANGS[LANG_COUNT] = {
    // 0: Español
    { "ES", "En sesión", "En línea · 4G", "Tailscale P2P", "Iniciando...", "Listo · Wi-Fi",
      "Generando QR...", "Escanea desde BloodDesk Android", "Copiar código de acceso", "Nuevo",
      "Conectar a otro PC", "Pega el código de acceso o IP", "Conectar",
      "Acceso fijo sin asistencia", "Activa", "Desactivada",
      "Contraseña permanente (mín. 4)", "Guardar", "Quitar", "Iniciar con Windows",
      "Recientes", "Los equipos a los que te conectes aparecerán aquí",
      "Abrir visor web", "Copiar enlace", "Copiar Tailscale",
      "Código copiado", "ID permanente copiado", "PIN actualizado", "Enlace copiado",
      "Código Tailscale copiado", "Pega un código de acceso", "Abriendo sesión...",
      "Contraseña fija guardada", "Contraseña fija eliminada", "Mínimo 4 caracteres",
      "Inicio con Windows activado", "Inicio con Windows desactivado", "Modo %d FPS activado", "PC Remoto",
      "Ej: PC de Dafenx", "Nombre guardado",
      "Actualizar %s", "Actualizando...", "Abriendo página de descarga...",
      "Fuente", "Pantalla completa",
      "Relay", "host:21116 (opcional)", "Relay guardado", "Relay quitado",
      "Configura un servidor Relay para conectar por ID", "No se pudo abrir el túnel Relay" },
    // 1: English
    { "EN", "In session", "Online · 4G", "Tailscale P2P", "Starting...", "Ready · Wi-Fi",
      "Generating QR...", "Scan with BloodDesk Android", "Copy access code", "New",
      "Connect to another PC", "Paste access code or IP", "Connect",
      "Unattended persistent access", "Active", "Off",
      "Permanent password (min 4)", "Save", "Clear", "Start with Windows",
      "Recent", "Computers you connect to will appear here",
      "Open web viewer", "Copy link", "Copy Tailscale",
      "Code copied", "Permanent ID copied", "PIN refreshed", "Link copied",
      "Tailscale code copied", "Paste an access code", "Opening session...",
      "Unattended password saved", "Unattended password cleared", "Minimum 4 characters",
      "Auto-start enabled", "Auto-start disabled", "%d FPS mode active", "Remote PC",
      "e.g. Dafenx's PC", "Name saved",
      "Update %s", "Updating...", "Opening release page...",
      "Source", "Full screen",
      "Relay", "host:21116 (optional)", "Relay saved", "Relay cleared",
      "Set a Relay server to connect by Device ID", "Could not start Relay tunnel" },
    // 2: Français
    { "FR", "En session", "En ligne · 4G", "Tailscale P2P", "Connexion...", "Prêt",
      "Chargement QR...", "Scannez avec BloodDesk Android", "Copier le code d'accès", "Nouveau",
      "Connecter un autre PC", "Collez le code d'accès ou IP...", "Connecter",
      "Accès permanent sans présence", "Actif", "Inactif",
      "Mot de passe permanent (min 4)...", "Enregistrer", "Effacer", "Lancer avec Windows",
      "Récents", "Les ordinateurs récents apparaîtront ici.",
      "Ouvrir le lecteur web", "Copier le lien", "Copier Tailscale",
      "Code copié", "ID permanent copié", "PIN mis à jour", "Lien copié",
      "Code Tailscale copié", "Collez un code d'accès", "Ouverture...",
      "Mot de passe enregistré", "Mot de passe supprimé", "4 caractères minimum",
      "Démarrage auto activé", "Démarrage auto désactivé", "Mode %d FPS actif", "PC Distant",
      "ex. PC de Dafenx", "Nom enregistré",
      "MàJ %s", "Mise à jour...", "Ouverture de la page...",
      "Source", "Plein écran",
      "Relais", "hôte:21116 (optionnel)", "Relais enregistré", "Relais effacé",
      "Configurez un serveur Relais pour l'ID", "Impossible de démarrer le tunnel Relais" },
    // 3: Deutsch
    { "DE", "Verbunden", "Online · 4G", "Tailscale P2P", "Verbinde...", "Bereit",
      "QR wird geladen...", "Mit BloodDesk Android scannen", "Zugangscode kopieren", "Neu",
      "Mit anderem PC verbinden", "Zugangscode oder IP einfügen...", "Verbinden",
      "Unbeaufsichtigter Zugriff", "Aktiv", "Aus",
      "Dauerhaftes Passwort (min. 4)...", "Speichern", "Löschen", "Mit Windows starten",
      "Zuletzt genutzt", "Verbundene Computer erscheinen hier.",
      "Web-Viewer öffnen", "Link kopieren", "Tailscale kopieren",
      "Code kopiert", "Dauer-ID kopiert", "PIN erneuert", "Link kopiert",
      "Tailscale-Code kopiert", "Zugangscode einfügen", "Sitzung wird geöffnet...",
      "Passwort gespeichert", "Passwort entfernt", "Mindestens 4 Zeichen",
      "Autostart aktiviert", "Autostart deaktiviert", "%d-FPS-Modus aktiv", "Remote-PC",
      "z. B. Dafenx' PC", "Name gespeichert",
      "Update %s", "Lade Update...", "Öffne Downloadseite...",
      "Quelle", "Vollbild",
      "Relay", "host:21116 (optional)", "Relay gespeichert", "Relay entfernt",
      "Relay-Server für Geräte-ID festlegen", "Relay-Tunnel konnte nicht starten" },
    // 4: Português
    { "PT", "Em sessão", "Online · 4G", "Tailscale P2P", "Conectando...", "Pronto",
      "Carregando QR...", "Escaneie no BloodDesk Android", "Copiar código de acesso", "Novo",
      "Conectar a outro PC", "Cole o código de acesso ou IP...", "Conectar",
      "Acesso fixo sem assistência", "Ativo", "Desligado",
      "Senha permanente (mín. 4)...", "Salvar", "Remover", "Iniciar com Windows",
      "Recentes", "Os computadores conectados aparecerão aqui.",
      "Abrir visor web", "Copiar link", "Copiar Tailscale",
      "Código copiado", "ID permanente copiado", "PIN atualizado", "Link copiado",
      "Código Tailscale copiado", "Cole um código de acesso", "Abrindo sessão...",
      "Senha permanente salva", "Senha removida", "Mínimo 4 caracteres",
      "Início automático ativado", "Início automático desativado", "Modo %d FPS ativo", "PC Remoto",
      "Ex: PC do Dafenx", "Nome salvo",
      "Atualizar %s", "Atualizando...", "Abrindo página de download...",
      "Fonte", "Tela cheia",
      "Relay", "host:21116 (opcional)", "Relay salvo", "Relay removido",
      "Configure um servidor Relay para conectar por ID", "Não foi possível iniciar o túnel Relay" },
    // 5: Italiano
    { "IT", "In sessione", "Online · 4G", "Tailscale P2P", "Connessione...", "Pronto",
      "Caricamento QR...", "Scansiona con BloodDesk Android", "Copia codice di accesso", "Nuovo",
      "Connetti a un altro PC", "Incolla codice di accesso o IP...", "Connetti",
      "Accesso fisso non presidiato", "Attivo", "Spento",
      "Password fissa (min. 4)...", "Salva", "Rimuovi", "Avvia con Windows",
      "Recenti", "I computer a cui ti connetti appariranno qui.",
      "Apri viewer web", "Copia link", "Copia Tailscale",
      "Codice copiato", "ID permanente copiato", "PIN aggiornato", "Link copiato",
      "Codice Tailscale copiato", "Incolla un codice", "Apertura sessione...",
      "Password fissa salvata", "Password rimossa", "Minimo 4 caratteri",
      "Avvio con Windows attivo", "Avvio con Windows disattivo", "Modalità %d FPS attiva", "PC Remoto",
      "Es: PC di Dafenx", "Nome salvato",
      "Aggiorna %s", "Aggiorno...", "Apertura pagina download...",
      "Sorgente", "Schermo intero",
      "Relay", "host:21116 (opzionale)", "Relay salvato", "Relay rimosso",
      "Imposta un server Relay per connetterti per ID", "Impossibile avviare il tunnel Relay" },
    // 6: 日本語
    { "JA", "接続中", "オンライン · 4G", "Tailscale P2P", "接続中...", "待機中",
      "QR読込中...", "BloodDesk Androidでスキャン", "アクセスコードをコピー", "更新",
      "他のPCに接続", "アクセスコードまたはIPを入力...", "接続",
      "常時リモートアクセス", "有効", "無効",
      "固定パスワード (4文字以上)...", "保存", "削除", "Windows起動時に開始",
      "最近の接続", "接続したPCがここに表示されます。",
      "Webビューアを開く", "リンクをコピー", "Tailscaleをコピー",
      "コードをコピーしました", "固定IDをコピーしました", "PINを更新しました", "リンクをコピーしました",
      "Tailscaleコードをコピーしました", "コードを入力してください", "セッションを開いています...",
      "固定パスワードを保存しました", "固定パスワードを削除しました", "4文字以上で入力してください",
      "自動起動を有効にしました", "自動起動を無効にしました", "%d FPS モード有効", "リモートPC",
      "例: 自宅PC", "名前を保存しました",
      "更新 %s", "更新中...", "リリースページを開きます...",
      "画面", "フルスクリーン",
      "Relay", "host:21116 (任意)", "Relayを保存しました", "Relayを削除しました",
      "ID接続にはRelayサーバーを設定してください", "Relayトンネルを開始できませんでした" },
    // 7: 中文
    { "ZH", "会话中", "在线 · 4G", "Tailscale 直连", "连接中...", "就绪",
      "正在生成二维码...", "使用 BloodDesk Android 扫码", "复制访问码", "刷新",
      "连接到其他电脑", "粘贴访问码或 IP 地址...", "连接",
      "无人值守固定访问", "已开启", "未开启",
      "永久密码 (至少4位)...", "保存", "清除", "随 Windows 自动启动",
      "最近连接", "您连接过的电脑将显示在这里。",
      "打开网页端", "复制链接", "复制 Tailscale",
      "访问码已复制", "永久 ID 已复制", "PIN 已更新", "链接已复制",
      "Tailscale 码已复制", "请输入访问码", "正在打开会话...",
      "固定密码已保存", "固定密码已清除", "密码至少 4 个字符",
      "已开启开机自启", "已关闭开机自启", "已切换至 %d FPS", "远程电脑",
      "例如: 朋友的电脑", "名称已保存",
      "更新 %s", "更新中...", "正在打开下载页...",
      "画面源", "全屏",
      "中继", "host:21116 (可选)", "中继已保存", "中继已清除",
      "请先配置中继服务器以通过 ID 连接", "无法启动中继隧道" }
};

// ==================== COMPACT PURE-C FIPS 180-4 SHA-256 ====================
static const uint32_t SHA256_K[64] = {
    0x428a2f98u,0x71374491u,0xb5c0fbcfu,0xe9b5dba5u,0x3956c25bu,0x59f111f1u,0x923f82a4u,0xab1c5ed5u,
    0xd807aa98u,0x12835b01u,0x243185beu,0x550c7dc3u,0x72be5d74u,0x80deb1feu,0x9bdc06a7u,0xc19bf174u,
    0xe49b69c1u,0xefbe4786u,0x0fc19dc6u,0x240ca1ccu,0x2de92c6fu,0x4a7484aau,0x5cb0a9dcu,0x76f988dau,
    0x983e5152u,0xa831c66du,0xb00327c8u,0xbf597fc7u,0xc6e00bf3u,0xd5a79147u,0x06ca6351u,0x14292967u,
    0x27b70a85u,0x2e1b2138u,0x4d2c6dfcu,0x53380d13u,0x650a7354u,0x766a0abbu,0x81c2c92eu,0x92722c85u,
    0xa2bfe8a1u,0xa81a664bu,0xc24b8b70u,0xc76c51a3u,0xd192e819u,0xd6990624u,0xf40e3585u,0x106aa070u,
    0x19a4c116u,0x1e376c08u,0x2748774cu,0x34b0bcb5u,0x391c0cb3u,0x4ed8aa4au,0x5b9cca4fu,0x682e6ff3u,
    0x748f82eeu,0x78a5636fu,0x84c87814u,0x8cc70208u,0x90befffau,0xa4506cebu,0xbef9a3f7u,0xc67178f2u
};

static inline uint32_t rotr32(uint32_t x, uint32_t n) { return (x >> n) | (x << (32u - n)); }

static void sha256_block(uint32_t s[8], const uint8_t b[64]) {
    uint32_t w[64];
    for (int i = 0; i < 16; i++) {
        w[i] = ((uint32_t)b[i*4] << 24) | ((uint32_t)b[i*4+1] << 16) | ((uint32_t)b[i*4+2] << 8) | b[i*4+3];
    }
    for (int i = 16; i < 64; i++) {
        uint32_t s0 = rotr32(w[i-15], 7) ^ rotr32(w[i-15], 18) ^ (w[i-15] >> 3);
        uint32_t s1 = rotr32(w[i-2], 17) ^ rotr32(w[i-2], 19) ^ (w[i-2] >> 10);
        w[i] = w[i-16] + s0 + w[i-7] + s1;
    }
    uint32_t a=s[0], bb=s[1], c=s[2], d=s[3], e=s[4], f=s[5], g=s[6], h=s[7];
    for (int i = 0; i < 64; i++) {
        uint32_t S1 = rotr32(e, 6) ^ rotr32(e, 11) ^ rotr32(e, 25);
        uint32_t ch = (e & f) ^ ((~e) & g);
        uint32_t t1 = h + S1 + ch + SHA256_K[i] + w[i];
        uint32_t S0 = rotr32(a, 2) ^ rotr32(a, 13) ^ rotr32(a, 22);
        uint32_t maj = (a & bb) ^ (a & c) ^ (bb & c);
        uint32_t t2 = S0 + maj;
        h = g; g = f; f = e; e = d + t1; d = c; c = bb; bb = a; a = t1 + t2;
    }
    s[0]+=a; s[1]+=bb; s[2]+=c; s[3]+=d; s[4]+=e; s[5]+=f; s[6]+=g; s[7]+=h;
}

static void sha256_hex(const uint8_t *data, size_t len, char out_hex[65]) {
    uint32_t s[8] = {
        0x6a09e667u,0xbb67ae85u,0x3c6ef372u,0xa54ff53au,
        0x510e527fu,0x9b05688cu,0x1f83d9abu,0x5be0cd19u
    };
    size_t i = 0;
    while (i + 64u <= len) { sha256_block(s, data + i); i += 64u; }
    uint8_t tail[128];
    memset(tail, 0, sizeof(tail));
    size_t rem = len - i;
    if (rem > 0) memcpy(tail, data + i, rem);
    tail[rem] = 0x80u;
    size_t total = (rem < 56u) ? 64u : 128u;
    uint64_t bits = (uint64_t)len * 8ull;
    for (int k = 0; k < 8; k++) tail[total - 1u - (size_t)k] = (uint8_t)((bits >> (k * 8)) & 0xFFu);
    sha256_block(s, tail);
    if (total == 128u) sha256_block(s, tail + 64);
    static const char HEX[] = "0123456789abcdef";
    for (int k = 0; k < 8; k++) {
        for (int n = 7; n >= 0; n--) {
            out_hex[k * 8 + (7 - n)] = HEX[(s[k] >> (n * 4)) & 0xFu];
        }
    }
    out_hex[64] = '\0';
}

typedef enum {
    FOCUS_NONE = 0,
    FOCUS_EDIT_REMOTE,
    FOCUS_EDIT_PASS,
    FOCUS_EDIT_RELAY,
    FOCUS_EDIT_RENAME,
    FOCUS_COPY_CODE,
    FOCUS_COPY_ID,
    FOCUS_COPY_PIN,
    FOCUS_REGEN_PIN,
    FOCUS_FPS_60,
    FOCUS_FPS_120,
    FOCUS_PICK_SOURCE,
    FOCUS_COPY_TS,
    FOCUS_OPEN_WEB,
    FOCUS_COPY_URL,
    FOCUS_UPDATE,
    FOCUS_CYCLE_LANG,
    FOCUS_CONNECT,
    FOCUS_SAVE_PASS,
    FOCUS_CLEAR_PASS,
    FOCUS_TOGGLE_AUTOSTART,
    FOCUS_SAVE_RELAY,
    FOCUS_RECENT_CONNECT_BASE,
    FOCUS_RECENT_EDIT_BASE = FOCUS_RECENT_CONNECT_BASE + MAX_RECENTS,
    FOCUS_RECENT_DEL_BASE = FOCUS_RECENT_EDIT_BASE + MAX_RECENTS,
    FOCUS_COUNT = FOCUS_RECENT_DEL_BASE + MAX_RECENTS
} FocusId;

typedef enum {
    ACT_NONE = 0,
    ACT_COPY_CODE,
    ACT_COPY_ID,
    ACT_COPY_PIN,
    ACT_REGEN_PIN,
    ACT_FPS_60,
    ACT_FPS_120,
    ACT_PICK_SOURCE,
    ACT_CYCLE_LANG,
    ACT_CONNECT,
    ACT_SAVE_PASS,
    ACT_CLEAR_PASS,
    ACT_SAVE_RELAY,
    ACT_TOGGLE_AUTOSTART,
    ACT_COPY_TS,
    ACT_OPEN_WEB,
    ACT_COPY_URL,
    ACT_UPDATE,
    ACT_RECENT_BASE = 100,
    ACT_RECENT_DEL_BASE = 200,
    ACT_RECENT_EDIT_BASE = 300
} ActionId;

typedef struct {
    RECT rc;
    ActionId id;
} HitBox;

typedef struct {
    char label[64];
    char code[160];
} RecentItem;

typedef struct {
    HWND hwnd;
    HWND edit_remote;
    HWND edit_pass;
    HWND edit_rename;
    HWND edit_relay;
    WNDPROC orig_remote_proc;
    WNDPROC orig_pass_proc;
    WNDPROC orig_rename_proc;
    WNDPROC orig_relay_proc;
    HBRUSH edit_brush;
    HICON app_icon;
    HFONT f_serif, f_serif_it, f_h1, f_h2, f_body, f_small, f_mono, f_mono_sm, f_tiny;
    float dpi;

    HDC mem_dc;
    HBITMAP dib;
    uint32_t *px;
    int w, h;

    HitBox hits[256];
    int hit_count;
    ActionId hover_id;
    ActionId press_id;
    int tracking_mouse;
    FocusId focus_id;
    RECT focus_rc[FOCUS_COUNT];
    int fast_poll;

    int lang;
    int target_fps;
    int autostart_on;
    int has_unattended;
    char pass_hash[128];
    char relay[192];
    char relay_key[128];

    int port;
    int wan_ready;
    int wan_connecting;
    int wan_registered;
    int wan_restart_pending;
    int wan_retries;
    volatile LONG wan_gen;
    DWORD cf_next_launch_tick;
    int viewer_connected;
    int host_running;

    char device_id[32];
    char pin[16];
    char pair_code[128];
    char web_url[256];
    char wan_host[160];
    char ts_ip[48];
    char ts_code[64];
    char toast_msg[128];
    DWORD toast_until;

    int qr_size;
    uint8_t qr_mods[45 * 45];

    PROCESS_INFORMATION host_pi;
    HANDLE host_stdout_r;
    char host_line_buf[4096];
    int host_line_len;

    PROCESS_INFORMATION cf_pi;
    HANDLE cf_stderr_r;
    char cf_line_buf[2048];
    int cf_line_len;
    int cf_line_overflow;

    PROCESS_INFORMATION relay_pi;

    RecentItem recents[MAX_RECENTS];
    int recent_count;
    int recent_scroll;
    int recent_visible;
    RECT recents_rc;
    int edit_recent_idx;
    DWORD rename_closed_tick;
    int rename_closed_idx;

    int update_avail;
    int update_busy;
    char update_tag[32];
    HANDLE upd_stop_evt;

    char target_win_hwnd[32];
    char target_win_label[64];
    RECT src_btn_rc;
} GuiApp;

static GuiApp g_app;

static const LangPack *L(void) { return &LANGS[g_app.lang % LANG_COUNT]; }
static int dp(int v) { return (int)roundf((float)v * g_app.dpi); }

static uint32_t rgb_to_bgra(uint32_t c, uint8_t a) {
    uint32_t r = (c >> 16) & 0xFFu;
    uint32_t g = (c >> 8) & 0xFFu;
    uint32_t b = c & 0xFFu;
    return ((uint32_t)a << 24) | (r << 16) | (g << 8) | b;
}

static COLORREF rgb_to_cref(uint32_t c) {
    return RGB((c >> 16) & 0xFF, (c >> 8) & 0xFF, c & 0xFF);
}

static inline void blend_px(uint32_t *dst, uint32_t col, float alpha) {
    if (alpha <= 0.004f) return;
    if (alpha >= 0.996f) { *dst = rgb_to_bgra(col, 255); return; }
    uint32_t d = *dst;
    uint32_t dr = (d >> 16) & 0xFFu, dg = (d >> 8) & 0xFFu, db = d & 0xFFu;
    uint32_t sr = (col >> 16) & 0xFFu, sg = (col >> 8) & 0xFFu, sb = col & 0xFFu;
    uint32_t a = (uint32_t)(alpha * 255.0f + 0.5f);
    uint32_t ia = 255u - a;
    *dst = 0xFF000000u
        | (((sr * a + dr * ia) / 255u) << 16)
        | (((sg * a + dg * ia) / 255u) << 8)
        | ((sb * a + db * ia) / 255u);
}

static void fill_rect(int x, int y, int rw, int rh, uint32_t col) {
    int x0 = x < 0 ? 0 : x;
    int y0 = y < 0 ? 0 : y;
    int x1 = x + rw > g_app.w ? g_app.w : x + rw;
    int y1 = y + rh > g_app.h ? g_app.h : y + rh;
    uint32_t v = rgb_to_bgra(col, 255);
    for (int py = y0; py < y1; py++) {
        uint32_t *row = g_app.px + (size_t)py * (size_t)g_app.w;
        for (int px = x0; px < x1; px++) row[px] = v;
    }
}

static void fill_round_rect(int x, int y, int rw, int rh, float rad, uint32_t fill, uint32_t border) {
    if (rw <= 0 || rh <= 0) return;
    int x0 = x - 1 < 0 ? 0 : x - 1;
    int y0 = y - 1 < 0 ? 0 : y - 1;
    int x1 = x + rw + 1 > g_app.w ? g_app.w : x + rw + 1;
    int y1 = y + rh + 1 > g_app.h ? g_app.h : y + rh + 1;
    float cx = (float)x + (float)rw * 0.5f;
    float cy = (float)y + (float)rh * 0.5f;
    float hx = (float)rw * 0.5f - rad;
    float hy = (float)rh * 0.5f - rad;
    int has_border = (border != 0xFFFFFFFFu && border != fill);

    for (int py = y0; py < y1; py++) {
        float dy = fabsf(((float)py + 0.5f) - cy) - hy;
        float qy = dy > 0.0f ? dy : 0.0f;
        uint32_t *row = g_app.px + (size_t)py * (size_t)g_app.w;
        for (int px = x0; px < x1; px++) {
            float dx = fabsf(((float)px + 0.5f) - cx) - hx;
            float qx = dx > 0.0f ? dx : 0.0f;
            float inside = dx > dy ? dx : dy;
            float dist = sqrtf(qx * qx + qy * qy) + (inside < 0.0f ? inside : 0.0f) - rad;
            if (dist < 0.7f) {
                float cov = 0.5f - dist;
                if (cov > 1.0f) cov = 1.0f;
                if (cov < 0.0f) cov = 0.0f;
                if (has_border && dist > -1.35f) {
                    float bmix = dist + 1.35f;
                    if (bmix > 1.0f) bmix = 1.0f;
                    if (bmix < 0.0f) bmix = 0.0f;
                    blend_px(&row[px], fill, cov * (1.0f - bmix));
                    blend_px(&row[px], border, cov * bmix);
                } else {
                    blend_px(&row[px], fill, cov);
                }
            }
        }
    }
}

static void stroke_round_rect(int x, int y, int rw, int rh, float rad, uint32_t col, float thick) {
    if (rw <= 0 || rh <= 0) return;
    int x0 = x - 2 < 0 ? 0 : x - 2;
    int y0 = y - 2 < 0 ? 0 : y - 2;
    int x1 = x + rw + 2 > g_app.w ? g_app.w : x + rw + 2;
    int y1 = y + rh + 2 > g_app.h ? g_app.h : y + rh + 2;
    float cx = (float)x + (float)rw * 0.5f;
    float cy = (float)y + (float)rh * 0.5f;
    float hx = (float)rw * 0.5f - rad;
    float hy = (float)rh * 0.5f - rad;
    for (int py = y0; py < y1; py++) {
        float dy = fabsf(((float)py + 0.5f) - cy) - hy;
        float qy = dy > 0.0f ? dy : 0.0f;
        uint32_t *row = g_app.px + (size_t)py * (size_t)g_app.w;
        for (int px = x0; px < x1; px++) {
            float dx = fabsf(((float)px + 0.5f) - cx) - hx;
            float qx = dx > 0.0f ? dx : 0.0f;
            float inside = dx > dy ? dx : dy;
            float dist = sqrtf(qx * qx + qy * qy) + (inside < 0.0f ? inside : 0.0f) - rad;
            float band = fabsf(dist + thick * 0.5f) - thick * 0.5f;
            float cov = 0.5f - band;
            if (cov > 1.0f) cov = 1.0f;
            if (cov > 0.0f) blend_px(&row[px], col, cov);
        }
    }
}

static void fill_circle(float cx, float cy, float rad, uint32_t col) {
    int x0 = (int)floorf(cx - rad - 1.0f);
    int y0 = (int)floorf(cy - rad - 1.0f);
    int x1 = (int)ceilf(cx + rad + 1.0f);
    int y1 = (int)ceilf(cy + rad + 1.0f);
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > g_app.w) x1 = g_app.w;
    if (y1 > g_app.h) y1 = g_app.h;
    for (int py = y0; py < y1; py++) {
        float dy = ((float)py + 0.5f) - cy;
        uint32_t *row = g_app.px + (size_t)py * (size_t)g_app.w;
        for (int px = x0; px < x1; px++) {
            float dx = ((float)px + 0.5f) - cx;
            float dist = sqrtf(dx * dx + dy * dy) - rad;
            if (dist < 0.7f) {
                float cov = 0.5f - dist;
                if (cov > 1.0f) cov = 1.0f;
                if (cov > 0.0f) blend_px(&row[px], col, cov);
            }
        }
    }
}

// Anti-aliased line segment & crisp 1.25px vector icons drawn directly onto our 32-bit DIB.
static void draw_line_aa(float x0, float y0, float x1, float y1, float thick, uint32_t col) {
    float dx = x1 - x0, dy = y1 - y0;
    float len2 = dx * dx + dy * dy;
    float half = thick * 0.5f;
    int bx0 = (int)floorf((x0 < x1 ? x0 : x1) - half - 1.0f);
    int by0 = (int)floorf((y0 < y1 ? y0 : y1) - half - 1.0f);
    int bx1 = (int)ceilf((x0 > x1 ? x0 : x1) + half + 1.0f);
    int by1 = (int)ceilf((y0 > y1 ? y0 : y1) + half + 1.0f);
    if (bx0 < 0) bx0 = 0;
    if (by0 < 0) by0 = 0;
    if (bx1 > g_app.w) bx1 = g_app.w;
    if (by1 > g_app.h) by1 = g_app.h;
    for (int py = by0; py < by1; py++) {
        uint32_t *row = g_app.px + (size_t)py * (size_t)g_app.w;
        float fy = (float)py + 0.5f;
        for (int px = bx0; px < bx1; px++) {
            float fx = (float)px + 0.5f;
            float t = len2 > 0.0001f ? (((fx - x0) * dx + (fy - y0) * dy) / len2) : 0.0f;
            if (t < 0.0f) t = 0.0f;
            if (t > 1.0f) t = 1.0f;
            float cx = x0 + t * dx, cy = y0 + t * dy;
            float dist = sqrtf((fx - cx) * (fx - cx) + (fy - cy) * (fy - cy)) - half;
            if (dist < 0.7f) {
                float cov = 0.5f - dist;
                if (cov > 1.0f) cov = 1.0f;
                if (cov > 0.0f) blend_px(&row[px], col, cov);
            }
        }
    }
}

static void stroke_rect_aa(float x, float y, float w, float h, float t, uint32_t col) {
    draw_line_aa(x, y, x + w, y, t, col);
    draw_line_aa(x + w, y, x + w, y + h, t, col);
    draw_line_aa(x + w, y + h, x, y + h, t, col);
    draw_line_aa(x, y + h, x, y, t, col);
}

static void draw_icon_copy(float cx, float cy, float s, uint32_t col) {
    float t = 1.25f * g_app.dpi;
    stroke_rect_aa(cx - s * 0.25f, cy - s * 0.25f, s * 0.72f, s * 0.78f, t, col);
    draw_line_aa(cx - s * 0.52f, cy - s * 0.52f, cx + s * 0.16f, cy - s * 0.52f, t, col);
    draw_line_aa(cx - s * 0.52f, cy - s * 0.52f, cx - s * 0.52f, cy + s * 0.22f, t, col);
}

static void draw_icon_globe(float cx, float cy, float s, uint32_t col) {
    float t = 1.25f * g_app.dpi;
    stroke_rect_aa(cx - s * 0.50f, cy - s * 0.42f, s, s * 0.84f, t, col);
    draw_line_aa(cx - s * 0.50f, cy - s * 0.12f, cx + s * 0.50f, cy - s * 0.12f, t, col);
}

static void draw_icon_link(float cx, float cy, float s, uint32_t col) {
    float t = 1.25f * g_app.dpi;
    draw_line_aa(cx - s * 0.45f, cy + s * 0.18f, cx - s * 0.05f, cy - s * 0.22f, t, col);
    draw_line_aa(cx + s * 0.05f, cy + s * 0.22f, cx + s * 0.45f, cy - s * 0.18f, t, col);
    draw_line_aa(cx - s * 0.22f, cy + s * 0.02f, cx + s * 0.22f, cy - s * 0.02f, t, col);
}

static void draw_icon_clock(float cx, float cy, float r, uint32_t col) {
    float t = 1.25f * g_app.dpi;
    for (int i = 0; i < 16; i++) {
        float a0 = (float)i * (6.2831853f / 16.0f);
        float a1 = (float)(i + 1) * (6.2831853f / 16.0f);
        draw_line_aa(cx + cosf(a0) * r, cy + sinf(a0) * r, cx + cosf(a1) * r, cy + sinf(a1) * r, t, col);
    }
    draw_line_aa(cx, cy, cx, cy - r * 0.52f, t, col);
    draw_line_aa(cx, cy, cx + r * 0.42f, cy + r * 0.18f, t, col);
}

static void draw_icon_edit(float cx, float cy, float s, uint32_t col) {
    float t = 1.25f * g_app.dpi;
    draw_line_aa(cx - s * 0.36f, cy + s * 0.36f, cx + s * 0.30f, cy - s * 0.30f, t, col);
    draw_line_aa(cx - s * 0.16f, cy + s * 0.44f, cx + s * 0.44f, cy - s * 0.16f, t, col);
    draw_line_aa(cx + s * 0.30f, cy - s * 0.30f, cx + s * 0.44f, cy - s * 0.16f, t, col);
    draw_line_aa(cx - s * 0.36f, cy + s * 0.36f, cx - s * 0.44f, cy + s * 0.44f, t, col);
    draw_line_aa(cx - s * 0.16f, cy + s * 0.44f, cx - s * 0.44f, cy + s * 0.44f, t, col);
}

static int measure_text_utf8(const char *utf8, HFONT f) {
    if (!utf8 || !utf8[0]) return 0;
    wchar_t wbuf[256];
    int n = MultiByteToWideChar(CP_UTF8, 0, utf8, -1, wbuf, 256);
    if (n <= 1) return 0;
    HFONT old = (HFONT)SelectObject(g_app.mem_dc, f);
    SIZE sz = {0, 0};
    GetTextExtentPoint32W(g_app.mem_dc, wbuf, n - 1, &sz);
    SelectObject(g_app.mem_dc, old);
    return sz.cx;
}

// Real anti-aliased toggle switch (replaces clunky ASCII circle buttons).
static void draw_toggle_switch(int x, int y, int on, ActionId id) {
    int tw = dp(36), th = dp(20);
    int hov = (g_app.hover_id == id);
    uint32_t track = on ? (hov ? C_CRIMSON_HI : C_CRIMSON) : (hov ? C_SURFACE_PR : C_SURFACE_HI);
    uint32_t border = on ? track : C_BORDER_HI;
    fill_round_rect(x, y, tw, th, (float)th * 0.5f, track, border);
    float kr = (float)dp(7);
    float kx = on ? (float)(x + tw - dp(10)) : (float)(x + dp(10));
    float ky = (float)(y + th / 2);
    fill_circle(kx, ky, kr, 0xF7F7F8u);
}

// Editorial BloodDesk serif wordmark: Crimson Italic "Blood" + Warm Ivory Roman "Desk".
static void draw_wordmark(int x, int y, int h) {
    SetBkMode(g_app.mem_dc, TRANSPARENT);
    HFONT old = (HFONT)SelectObject(g_app.mem_dc, g_app.f_serif_it);
    SIZE sz_b = {0, 0};
    GetTextExtentPoint32W(g_app.mem_dc, L"Blood", 5, &sz_b);
    SetTextColor(g_app.mem_dc, rgb_to_cref(0xE81C44u));
    RECT rb = { x, y, x + sz_b.cx + dp(6), y + h };
    DrawTextW(g_app.mem_dc, L"Blood", 5, &rb, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    SelectObject(g_app.mem_dc, g_app.f_serif);
    SetTextColor(g_app.mem_dc, rgb_to_cref(C_TEXT));
    RECT rd = { x + sz_b.cx + dp(1), y, x + sz_b.cx + dp(96), y + h };
    DrawTextW(g_app.mem_dc, L"Desk", 4, &rd, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    SelectObject(g_app.mem_dc, old);
}

static HICON create_brand_icon(int sz) {
    BITMAPV5HEADER bi;
    memset(&bi, 0, sizeof(bi));
    bi.bV5Size = sizeof(bi);
    bi.bV5Width = sz;
    bi.bV5Height = -sz;
    bi.bV5Planes = 1;
    bi.bV5BitCount = 32;
    bi.bV5Compression = BI_BITFIELDS;
    bi.bV5RedMask = 0x00FF0000u;
    bi.bV5GreenMask = 0x0000FF00u;
    bi.bV5BlueMask = 0x000000FFu;
    bi.bV5AlphaMask = 0xFF000000u;
    uint32_t *bits = NULL;
    HDC sdc = GetDC(NULL);
    HBITMAP color_bmp = CreateDIBSection(sdc, (BITMAPINFO *)&bi, DIB_RGB_COLORS, (void **)&bits, NULL, 0);
    if (sdc) ReleaseDC(NULL, sdc);
    if (!color_bmp || !bits) return NULL;
    memset(bits, 0, (size_t)sz * (size_t)sz * 4u);

    float cx = (float)sz * 0.5f, cy = (float)sz * 0.57f;
    float r = (float)sz * 0.28f, tip_y = (float)sz * 0.14f;
    float rad = (float)sz * 0.24f, hx = (float)sz * 0.5f - rad, hy = (float)sz * 0.5f - rad;
    for (int py = 0; py < sz; py++) {
        float fy = (float)py + 0.5f;
        float dy0 = fabsf(fy - (float)sz * 0.5f) - hy;
        float qy0 = dy0 > 0.0f ? dy0 : 0.0f;
        for (int px = 0; px < sz; px++) {
            float fx = (float)px + 0.5f;
            float dx0 = fabsf(fx - (float)sz * 0.5f) - hx;
            float qx0 = dx0 > 0.0f ? dx0 : 0.0f;
            float inside0 = dx0 > dy0 ? dx0 : dy0;
            float dist0 = sqrtf(qx0 * qx0 + qy0 * qy0) + (inside0 < 0.0f ? inside0 : 0.0f) - rad;
            if (dist0 > 0.5f) continue;
            uint32_t col = (dist0 > -1.3f) ? C_BORDER_HI : 0x0A0B0Fu;
            int in_drop = 0;
            if (fy >= cy) {
                float dx = fx - cx, dy = fy - cy;
                if (dx * dx + dy * dy <= r * r) in_drop = 1;
            } else if (fy >= tip_y) {
                float t = (fy - tip_y) / (cy - tip_y);
                if (fabsf(fx - cx) <= r * t) in_drop = 1;
            }
            if (in_drop && fabsf(fx - cx) >= 1.0f && fabsf(fy - cy) >= 1.0f) {
                col = (fx >= cx && fy < cy) ? 0xFF3358u : ((fx < cx && fy >= cy) ? 0x9E0D2Au : C_CRIMSON);
            }
            bits[py * sz + px] = rgb_to_bgra(col, 255);
        }
    }
    HBITMAP mask_bmp = CreateBitmap(sz, sz, 1, 1, NULL);
    ICONINFO ii;
    memset(&ii, 0, sizeof(ii));
    ii.fIcon = TRUE;
    ii.hbmMask = mask_bmp;
    ii.hbmColor = color_bmp;
    HICON icon = CreateIconIndirect(&ii);
    DeleteObject(color_bmp);
    DeleteObject(mask_bmp);
    return icon;
}

static LRESULT CALLBACK edit_subproc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    WNDPROC orig = (hwnd == g_app.edit_pass) ? g_app.orig_pass_proc
        : ((hwnd == g_app.edit_rename) ? g_app.orig_rename_proc
        : ((hwnd == g_app.edit_relay) ? g_app.orig_relay_proc : g_app.orig_remote_proc));
    if (msg == WM_PAINT && GetWindowTextLengthW(hwnd) == 0 && GetFocus() != hwnd) {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        if (hdc) {
            RECT rc;
            GetClientRect(hwnd, &rc);
            FillRect(hdc, &rc, g_app.edit_brush);
            const char *ph = (hwnd == g_app.edit_pass) ? L()->pass_ph
                : ((hwnd == g_app.edit_rename) ? L()->rename_ph
                : ((hwnd == g_app.edit_relay) ? L()->relay_ph : L()->connect_ph));
            wchar_t wph[128];
            int n = MultiByteToWideChar(CP_UTF8, 0, ph, -1, wph, 128);
            HFONT old = (HFONT)SelectObject(hdc, g_app.f_body);
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, rgb_to_cref(C_MUTED));
            if (n > 1) DrawTextW(hdc, wph, n - 1, &rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            SelectObject(hdc, old);
        }
        EndPaint(hwnd, &ps);
        return 0;
    }
    LRESULT r = CallWindowProcW(orig, hwnd, msg, wp, lp);
    if (msg == WM_SETFOCUS || msg == WM_KILLFOCUS) InvalidateRect(hwnd, NULL, TRUE);
    return r;
}

static void add_hit(int x, int y, int rw, int rh, ActionId id) {
    if (g_app.hit_count >= 256) return;
    HitBox *hb = &g_app.hits[g_app.hit_count++];
    hb->rc.left = x; hb->rc.top = y; hb->rc.right = x + rw; hb->rc.bottom = y + rh;
    hb->id = id;
}

static void draw_text_utf8(const char *utf8, int x, int y, int rw, int rh, HFONT f, uint32_t col, UINT flags) {
    if (!utf8 || !utf8[0]) return;
    wchar_t wbuf[256];
    int n = MultiByteToWideChar(CP_UTF8, 0, utf8, -1, wbuf, 256);
    if (n <= 1) return;
    HFONT old = (HFONT)SelectObject(g_app.mem_dc, f);
    SetBkMode(g_app.mem_dc, TRANSPARENT);
    SetTextColor(g_app.mem_dc, rgb_to_cref(col));
    RECT rc = { x, y, x + rw, y + rh };
    DrawTextW(g_app.mem_dc, wbuf, n - 1, &rc, flags | DT_NOPREFIX);
    SelectObject(g_app.mem_dc, old);
}

static void draw_button(int x, int y, int rw, int rh, const char *label, ActionId id, int style, HFONT f) {
    // style: 0 = surface, 1 = primary crimson, 2 = quiet ghost, 3 = emerald tint active
    int hov = (g_app.hover_id == id);
    int prs = (g_app.press_id == id);
    uint32_t bg, bd, fg;
    if (style == 1) {
        bg = prs ? C_CRIMSON_PR : (hov ? C_CRIMSON_HI : C_CRIMSON);
        bd = bg;
        fg = 0xFFFFFFu;
    } else if (style == 2) {
        bg = prs ? C_SURFACE_HI : (hov ? C_SURFACE : C_BG);
        bd = hov ? C_BORDER : bg;
        fg = hov ? C_TEXT : C_SEC;
    } else if (style == 3) {
        bg = prs ? 0x0C3A2Du : (hov ? 0x104737u : 0x0D3328u);
        bd = 0x196950u;
        fg = 0x6EE7B7u;
    } else {
        bg = prs ? C_SURFACE_PR : (hov ? C_SURFACE_HI : C_SURFACE);
        bd = hov ? C_BORDER_HI : C_BORDER;
        fg = C_TEXT;
    }
    fill_round_rect(x, y, rw, rh, (float)dp(9), bg, bd);
    draw_text_utf8(label, x + dp(6), y, rw - dp(12), rh, f ? f : g_app.f_body, fg, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    add_hit(x, y, rw, rh, id);
}

static void show_toast(const char *msg) {
    snprintf(g_app.toast_msg, sizeof(g_app.toast_msg), "%s", msg);
    g_app.toast_until = GetTickCount() + 2200u;
    InvalidateRect(g_app.hwnd, NULL, FALSE);
}

static void copy_to_clipboard(const char *text) {
    if (!text || !text[0]) return;
    int wlen = MultiByteToWideChar(CP_UTF8, 0, text, -1, NULL, 0);
    if (wlen <= 0) return;
    HGLOBAL hm = GlobalAlloc(GMEM_MOVEABLE, (size_t)wlen * sizeof(wchar_t));
    if (!hm) return;
    wchar_t *wp = (wchar_t *)GlobalLock(hm);
    if (!wp) { GlobalFree(hm); return; }
    MultiByteToWideChar(CP_UTF8, 0, text, -1, wp, wlen);
    GlobalUnlock(hm);
    if (OpenClipboard(g_app.hwnd)) {
        EmptyClipboard();
        if (!SetClipboardData(CF_UNICODETEXT, hm)) {
            CloseClipboard();
            GlobalFree(hm);
            return;
        }
        CloseClipboard();
    } else {
        GlobalFree(hm);
    }
}

static void csprng_bytes(uint8_t *dst, size_t len) {
    if (BCryptGenRandom(NULL, dst, (ULONG)len, BCRYPT_USE_SYSTEM_PREFERRED_RNG) != 0) {
        // Fallback entropy only if Windows CNG unavailable
        LARGE_INTEGER qpc;
        QueryPerformanceCounter(&qpc);
        uint64_t s = (uint64_t)qpc.QuadPart ^ ((uint64_t)GetCurrentProcessId() << 32) ^ 0x9E3779B97F4A7C15ull;
        for (size_t i = 0; i < len; i++) {
            s ^= s >> 12; s ^= s << 25; s ^= s >> 27;
            dst[i] = (uint8_t)((s * 2685821657736338717ull) >> 56);
        }
    }
}

static void gen_random_pin(char out[16]) {
    uint32_t v = 0;
    csprng_bytes((uint8_t *)&v, sizeof(v));
    snprintf(out, 16, "%06u", (v % 900000u) + 100000u);
}

static int find_free_port(int start_port) {
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return start_port;
    int chosen = start_port;
    for (int p = start_port; p <= start_port + 32; p++) {
        SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (s == INVALID_SOCKET) continue;
        struct sockaddr_in sa;
        memset(&sa, 0, sizeof(sa));
        sa.sin_family = AF_INET;
        sa.sin_addr.s_addr = htonl(INADDR_ANY);
        sa.sin_port = htons((uint16_t)p);
        if (bind(s, (struct sockaddr *)&sa, sizeof(sa)) == 0) {
            closesocket(s);
            chosen = p;
            break;
        }
        closesocket(s);
    }
    WSACleanup();
    return chosen;
}

static void get_data_path_w(const wchar_t *filename, wchar_t out[MAX_PATH]) {
    wchar_t lad[MAX_PATH] = {0};
    if (!GetEnvironmentVariableW(L"LOCALAPPDATA", lad, MAX_PATH)) wcscpy(lad, L".");
    wchar_t dir[MAX_PATH];
    _snwprintf(dir, MAX_PATH, L"%ls\\BloodDesk", lad);
    CreateDirectoryW(dir, NULL);
    _snwprintf(out, MAX_PATH, L"%ls\\%ls", dir, filename);
}

static int detect_os_lang(void) {
    LANGID id = GetUserDefaultUILanguage();
    switch (PRIMARYLANGID(id)) {
        case LANG_SPANISH:    return L_ES;
        case LANG_ENGLISH:    return L_EN;
        case LANG_FRENCH:     return L_FR;
        case LANG_GERMAN:     return L_DE;
        case LANG_PORTUGUESE: return L_PT;
        case LANG_ITALIAN:    return L_IT;
        case LANG_JAPANESE:   return L_JA;
        case LANG_CHINESE:    return L_ZH;
        default:              return L_EN;
    }
}

static int check_autostart_registry(void) {
    HKEY hk = NULL;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Run", 0, KEY_READ, &hk) != ERROR_SUCCESS) {
        return 0;
    }
    DWORD type = 0, cb = 0;
    LONG rc = RegQueryValueExW(hk, L"BloodDesk", NULL, &type, NULL, &cb);
    RegCloseKey(hk);
    return (rc == ERROR_SUCCESS && cb > 0) ? 1 : 0;
}

static int set_autostart_registry(int enable) {
    HKEY hk = NULL;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Run", 0, KEY_SET_VALUE, &hk) != ERROR_SUCCESS) {
        return 0;
    }
    LONG rc;
    if (enable) {
        wchar_t exe[MAX_PATH], cmd[MAX_PATH + 32];
        GetModuleFileNameW(NULL, exe, MAX_PATH);
        _snwprintf(cmd, MAX_PATH + 32, L"\"%ls\" ui", exe);
        rc = RegSetValueExW(hk, L"BloodDesk", 0, REG_SZ, (const BYTE *)cmd, (DWORD)((wcslen(cmd) + 1) * sizeof(wchar_t)));
    } else {
        rc = RegDeleteValueW(hk, L"BloodDesk");
        if (rc == ERROR_FILE_NOT_FOUND) rc = ERROR_SUCCESS;
    }
    RegCloseKey(hk);
    return rc == ERROR_SUCCESS;
}

static void sanitize_cli_arg(char *dst, size_t cap, const char *src) {
    size_t o = 0;
    if (!dst || cap == 0) return;
    if (src) {
        for (size_t i = 0; src[i] && o + 1 < cap; i++) {
            unsigned char c = (unsigned char)src[i];
            if (c < 0x20u || c == 0x7Fu || c == '"') continue;
            dst[o++] = (char)c;
        }
    }
    dst[o] = '\0';
}

static int write_file_atomic_w(const wchar_t *path, const char *data, size_t len) {
    wchar_t tmp[MAX_PATH + 8];
    if (_snwprintf(tmp, MAX_PATH + 8, L"%ls.tmp", path) < 0) return 0;
    FILE *f = _wfopen(tmp, L"wb");
    if (!f) return 0;
    int ok = (len == 0 || fwrite(data, 1, len, f) == len) && fflush(f) == 0 && _commit(_fileno(f)) == 0;
    if (fclose(f) != 0) ok = 0;
    if (!ok) { DeleteFileW(tmp); return 0; }
    if (!MoveFileExW(tmp, path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(tmp);
        return 0;
    }
    return 1;
}

static void save_config(void) {
    wchar_t path[MAX_PATH];
    get_data_path_w(L"config.ini", path);
    char buf[1024];
    int n = snprintf(buf, sizeof(buf), "lang=%s\nfps=%d\n",
        LANGS[g_app.lang % LANG_COUNT].code, g_app.target_fps);
    if (n < 0) return;
    if (g_app.has_unattended && g_app.pass_hash[0] && (size_t)n < sizeof(buf)) {
        int m = snprintf(buf + n, sizeof(buf) - (size_t)n, "pass_hash=%s\n", g_app.pass_hash);
        if (m > 0) n += m;
    }
    if (g_app.relay[0] && (size_t)n < sizeof(buf)) {
        int m = snprintf(buf + n, sizeof(buf) - (size_t)n, "relay=%s\n", g_app.relay);
        if (m > 0) n += m;
    }
    if (g_app.relay_key[0] && (size_t)n < sizeof(buf)) {
        int m = snprintf(buf + n, sizeof(buf) - (size_t)n, "relay_key=%s\n", g_app.relay_key);
        if (m > 0) n += m;
    }
    if ((size_t)n >= sizeof(buf)) n = (int)sizeof(buf) - 1;
    write_file_atomic_w(path, buf, (size_t)n);
    SecureZeroMemory(buf, sizeof(buf));
}

static void load_config(void) {
    g_app.lang = detect_os_lang();
    g_app.target_fps = 60;
    g_app.has_unattended = 0;
    g_app.pass_hash[0] = '\0';
    g_app.relay[0] = '\0';
    g_app.relay_key[0] = '\0';
    g_app.autostart_on = check_autostart_registry();

    wchar_t path[MAX_PATH];
    get_data_path_w(L"config.ini", path);
    FILE *f = _wfopen(path, L"r");
    if (!f) return;
    char line[320];
    while (fgets(line, sizeof(line), f)) {
        char *nl = strpbrk(line, "\r\n");
        if (nl) *nl = '\0';
        if (strncmp(line, "lang=", 5) == 0) {
            for (int i = 0; i < LANG_COUNT; i++) {
                if (_stricmp(line + 5, LANGS[i].code) == 0) { g_app.lang = i; break; }
            }
        } else if (strncmp(line, "fps=", 4) == 0) {
            int fv = atoi(line + 4);
            if (fv == 120 || fv == 60) g_app.target_fps = fv;
        } else if (strncmp(line, "pass_hash=", 10) == 0) {
            if (strlen(line + 10) >= 66 && strchr(line + 10, ':')) {
                snprintf(g_app.pass_hash, sizeof(g_app.pass_hash), "%s", line + 10);
                g_app.has_unattended = 1;
            }
        } else if (strncmp(line, "relay=", 6) == 0) {
            sanitize_cli_arg(g_app.relay, sizeof(g_app.relay), line + 6);
        } else if (strncmp(line, "relay_key=", 10) == 0) {
            sanitize_cli_arg(g_app.relay_key, sizeof(g_app.relay_key), line + 10);
        }
    }
    SecureZeroMemory(line, sizeof(line));
    fclose(f);
}

static void make_salted_pass_hash(const char *password, char out[128]) {
    // 128-bit cryptographic salt from Windows BCryptGenRandom CSPRNG.
    uint8_t raw_salt[16];
    csprng_bytes(raw_salt, sizeof(raw_salt));
    static const char HEX[] = "0123456789abcdef";
    char salt[33];
    for (int i = 0; i < 16; i++) {
        salt[i * 2]     = HEX[(raw_salt[i] >> 4) & 0xFu];
        salt[i * 2 + 1] = HEX[raw_salt[i] & 0xFu];
    }
    salt[32] = '\0';

    char msg[320];
    int mlen = snprintf(msg, sizeof(msg), "BDK-PASS-V1:%s:%s", salt, password);
    if (mlen < 0) mlen = 0;
    if ((size_t)mlen >= sizeof(msg)) mlen = (int)sizeof(msg) - 1;
    char digest[65];
    sha256_hex((const uint8_t *)msg, (size_t)mlen, digest);
    SecureZeroMemory(msg, sizeof(msg));
    snprintf(out, 128, "%s:%s", salt, digest);
}

static void sanitize_label(char *dst, size_t cap, const char *src) {
    if (!dst || cap == 0) return;
    dst[0] = '\0';
    if (!src) return;
    while (*src == ' ' || *src == '\t' || *src == '\r' || *src == '\n') src++;
    size_t len = strlen(src);
    while (len > 0 && (src[len - 1] == ' ' || src[len - 1] == '\t' || src[len - 1] == '\r' || src[len - 1] == '\n')) len--;
    size_t out = 0;
    for (size_t i = 0; i < len && out + 1 < cap; i++) {
        unsigned char c = (unsigned char)src[i];
        dst[out++] = (c == '|' || c == '\r' || c == '\n' || c == '\t') ? ' ' : (char)c;
    }
    // Never cut inside a multi-byte UTF-8 sequence.
    if (out > 0 && out < len && (((unsigned char)src[out]) & 0xC0u) == 0x80u) {
        while (out > 0 && (((unsigned char)dst[out - 1]) & 0xC0u) == 0x80u) out--;
        if (out > 0 && (((unsigned char)dst[out - 1]) & 0x80u) != 0) out--;
    }
    while (out > 0 && dst[out - 1] == ' ') out--;
    dst[out] = '\0';
}

static void load_recents(void) {
    g_app.recent_count = 0;
    g_app.recent_scroll = 0;
    wchar_t path[MAX_PATH];
    get_data_path_w(L"recent.txt", path);
    FILE *f = _wfopen(path, L"r");
    if (!f) return;
    char line[320];
    while (g_app.recent_count < MAX_RECENTS && fgets(line, sizeof(line), f)) {
        char *nl = strpbrk(line, "\r\n");
        if (nl) *nl = '\0';
        char *bar = strchr(line, '|');
        if (!bar) continue;
        *bar = '\0';
        sanitize_label(g_app.recents[g_app.recent_count].label, 64, line);
        snprintf(g_app.recents[g_app.recent_count].code, 160, "%s", bar + 1);
        g_app.recent_count++;
    }
    fclose(f);
}

static void save_recents(void) {
    wchar_t path[MAX_PATH];
    get_data_path_w(L"recent.txt", path);
    size_t cap = (size_t)MAX_RECENTS * 240u + 64u;
    char *buf = (char *)malloc(cap);
    if (!buf) return;
    size_t off = 0;
    for (int i = 0; i < g_app.recent_count && off + 230u < cap; i++) {
        char clean[64];
        sanitize_label(clean, sizeof(clean), g_app.recents[i].label);
        int m = snprintf(buf + off, cap - off, "%s|%s\n", clean, g_app.recents[i].code);
        if (m > 0 && (size_t)m < cap - off) off += (size_t)m;
    }
    write_file_atomic_w(path, buf, off);
    free(buf);
}

static void finish_rename_recent(int commit);

static void add_recent(const char *code) {
    if (!code || !code[0]) return;
    if (g_app.edit_recent_idx >= 0) finish_rename_recent(0);
    for (int i = 0; i < g_app.recent_count; i++) {
        if (strcmp(g_app.recents[i].code, code) == 0) {
            RecentItem tmp = g_app.recents[i];
            memmove(&g_app.recents[1], &g_app.recents[0], (size_t)i * sizeof(RecentItem));
            g_app.recents[0] = tmp;
            g_app.recent_scroll = 0;
            save_recents();
            return;
        }
    }
    if (g_app.recent_count == MAX_RECENTS) g_app.recent_count = MAX_RECENTS - 1;
    memmove(&g_app.recents[1], &g_app.recents[0], (size_t)g_app.recent_count * sizeof(RecentItem));
    snprintf(g_app.recents[0].label, 64, "%s", L()->remote_pc);
    snprintf(g_app.recents[0].code, 160, "%s", code);
    g_app.recent_count++;
    g_app.recent_scroll = 0;
    save_recents();
}

static void stop_child(PROCESS_INFORMATION *pi, HANDLE *pipe_r) {
    if (pi->hProcess) {
        TerminateProcess(pi->hProcess, 0);
        WaitForSingleObject(pi->hProcess, 1500);
        CloseHandle(pi->hProcess);
        CloseHandle(pi->hThread);
        memset(pi, 0, sizeof(*pi));
    }
    if (pipe_r && *pipe_r) {
        CloseHandle(*pipe_r);
        *pipe_r = NULL;
    }
}

static void start_host_process(void) {
    stop_child(&g_app.host_pi, &g_app.host_stdout_r);
    g_app.host_running = 0;
    g_app.viewer_connected = 0;
    g_app.host_line_len = 0;

    wchar_t exe_path[MAX_PATH];
    GetModuleFileNameW(NULL, exe_path, MAX_PATH);

    wchar_t pin_w[32] = {0}, wan_w[192] = {0}, win_arg[96] = {0}, relay_arg[240] = {0}, rkey_w[128] = {0}, cmd[1280];
    MultiByteToWideChar(CP_UTF8, 0, g_app.pin, -1, pin_w, 32);
    if (g_app.target_win_hwnd[0]) {
        wchar_t win_w[32] = {0};
        MultiByteToWideChar(CP_UTF8, 0, g_app.target_win_hwnd, -1, win_w, 32);
        _snwprintf(win_arg, 96, L" --window %ls", win_w);
    }
    if (g_app.relay[0]) {
        char rclean[192];
        wchar_t rw[192] = {0};
        sanitize_cli_arg(rclean, sizeof(rclean), g_app.relay);
        if (rclean[0]) {
            MultiByteToWideChar(CP_UTF8, 0, rclean, -1, rw, 192);
            _snwprintf(relay_arg, 240, L" --relay \"%ls\"", rw);
        }
    }
    // Pass PIN and relay key via child env vars so other local users cannot read them from process command lines.
    SetEnvironmentVariableW(L"BDK_PIN", pin_w);
    if (g_app.relay[0] && g_app.relay_key[0]) {
        MultiByteToWideChar(CP_UTF8, 0, g_app.relay_key, -1, rkey_w, 128);
        SetEnvironmentVariableW(L"BDK_RELAY_KEY", rkey_w);
    } else {
        SetEnvironmentVariableW(L"BDK_RELAY_KEY", NULL);
    }
    if (g_app.wan_ready && g_app.wan_host[0]) {
        MultiByteToWideChar(CP_UTF8, 0, g_app.wan_host, -1, wan_w, 192);
        _snwprintf(cmd, 1280, L"\"%ls\" host --port %d --fps %d%ls%ls --public https://%ls --gui-ipc",
            exe_path, g_app.port, g_app.target_fps, win_arg, relay_arg, wan_w);
    } else {
        _snwprintf(cmd, 1280, L"\"%ls\" host --port %d --fps %d%ls%ls --gui-ipc",
            exe_path, g_app.port, g_app.target_fps, win_arg, relay_arg);
    }

    SECURITY_ATTRIBUTES sa = { sizeof(sa), NULL, TRUE };
    HANDLE r = NULL, w = NULL;
    if (!CreatePipe(&r, &w, &sa, 0)) {
        SetEnvironmentVariableW(L"BDK_PIN", NULL);
        SetEnvironmentVariableW(L"BDK_RELAY_KEY", NULL);
        return;
    }
    SetHandleInformation(r, HANDLE_FLAG_INHERIT, 0);

    STARTUPINFOW si;
    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    si.hStdOutput = w;
    si.hStdError = w;
    si.wShowWindow = SW_HIDE;

    if (CreateProcessW(NULL, cmd, NULL, NULL, TRUE, CREATE_NO_WINDOW, NULL, NULL, &si, &g_app.host_pi)) {
        g_app.host_stdout_r = r;
        g_app.host_running = 1;
    } else {
        CloseHandle(r);
    }
    SetEnvironmentVariableW(L"BDK_PIN", NULL);
    SetEnvironmentVariableW(L"BDK_RELAY_KEY", NULL);
    SecureZeroMemory(pin_w, sizeof(pin_w));
    SecureZeroMemory(rkey_w, sizeof(rkey_w));
    CloseHandle(w);
}

static void launch_cloudflared_now(void) {
    stop_child(&g_app.cf_pi, &g_app.cf_stderr_r);
    InterlockedIncrement(&g_app.wan_gen);
    g_app.wan_host[0] = '\0';
    g_app.wan_ready = 0;
    g_app.wan_registered = 0;
    g_app.cf_line_len = 0;
    g_app.cf_line_overflow = 0;
    g_app.cf_next_launch_tick = 0;

    wchar_t cf_path[MAX_PATH];
    get_data_path_w(L"cloudflared.exe", cf_path);
    if (GetFileAttributesW(cf_path) == INVALID_FILE_ATTRIBUTES) {
        g_app.wan_connecting = 0;
        return;
    }

    wchar_t cmd[512];
    _snwprintf(cmd, 512, L"\"%ls\" tunnel --url http://127.0.0.1:%d --no-autoupdate", cf_path, g_app.port);

    SECURITY_ATTRIBUTES sa = { sizeof(sa), NULL, TRUE };
    HANDLE r = NULL, w = NULL;
    if (!CreatePipe(&r, &w, &sa, 0)) return;
    SetHandleInformation(r, HANDLE_FLAG_INHERIT, 0);

    STARTUPINFOW si;
    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    si.hStdOutput = w;
    si.hStdError = w;
    si.wShowWindow = SW_HIDE;

    if (CreateProcessW(NULL, cmd, NULL, NULL, TRUE, CREATE_NO_WINDOW, NULL, NULL, &si, &g_app.cf_pi)) {
        g_app.cf_stderr_r = r;
        g_app.wan_connecting = 1;
    } else {
        CloseHandle(r);
        g_app.wan_connecting = 0;
    }
    CloseHandle(w);
}

static int verify_pe_file(const wchar_t *path, long long min_size) {
    FILE *f = _wfopen(path, L"rb");
    if (!f) return 0;
    uint8_t mz[2] = {0, 0};
    size_t rd = fread(mz, 1, 2, f);
    _fseeki64(f, 0, SEEK_END);
    long long sz = _ftelli64(f);
    fclose(f);
    return (rd == 2 && mz[0] == 'M' && mz[1] == 'Z' && sz >= min_size);
}

static DWORD WINAPI download_cf_thread(LPVOID param) {
    HWND target = (HWND)param;
    wchar_t cf_path[MAX_PATH], tmp_path[MAX_PATH], cmd[768];
    get_data_path_w(L"cloudflared.exe", cf_path);
    get_data_path_w(L"cloudflared.tmp", tmp_path);
    DeleteFileW(tmp_path);
    _snwprintf(cmd, 768,
        L"curl.exe -fsSL --max-time 55 -o \"%ls\" https://github.com/cloudflare/cloudflared/releases/latest/download/cloudflared-windows-amd64.exe",
        tmp_path);

    STARTUPINFOW si;
    PROCESS_INFORMATION pi;
    memset(&si, 0, sizeof(si));
    memset(&pi, 0, sizeof(pi));
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    if (CreateProcessW(NULL, cmd, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
        DWORD wr = WaitForSingleObject(pi.hProcess, 58000);
        DWORD code = 1;
        if (wr == WAIT_TIMEOUT) {
            TerminateProcess(pi.hProcess, 1);
            WaitForSingleObject(pi.hProcess, 2000);
        } else {
            GetExitCodeProcess(pi.hProcess, &code);
        }
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        if (code == 0 && verify_pe_file(tmp_path, 1000000LL)) {
            MoveFileExW(tmp_path, cf_path, MOVEFILE_REPLACE_EXISTING);
        } else {
            DeleteFileW(tmp_path);
        }
    }
    if (IsWindow(target)) PostMessageW(target, WM_CF_READY, 0, 0);
    return 0;
}

typedef struct {
    HWND target;
    char host[160];
    LONG gen;
} WanDnsCtx;

static int dns_skip_name(const uint8_t *resp, int n, int pos) {
    int jumps = 0;
    while (pos < n && jumps < 16) {
        uint8_t len = resp[pos];
        if (len == 0) return pos + 1;
        if ((len & 0xC0u) == 0xC0u) {
            if (pos + 1 >= n) return -1;
            return pos + 2;
        }
        if (len > 63u || pos + 1 + (int)len > n) return -1;
        pos += 1 + (int)len;
        jumps++;
    }
    return -1;
}

static int dns_qname_matches(const uint8_t *resp, int n, int pos, const char *host) {
    const char *p = host;
    while (*p) {
        if (pos >= n) return 0;
        uint8_t len = resp[pos++];
        if (len == 0 || len > 63u || pos + (int)len > n) return 0;
        const char *dot = strchr(p, '.');
        size_t hlen = dot ? (size_t)(dot - p) : strlen(p);
        if (hlen != (size_t)len || _strnicmp((const char *)(resp + pos), p, hlen) != 0) return 0;
        pos += (int)len;
        if (!dot) { p += hlen; break; }
        p = dot + 1;
    }
    return (*p == '\0' && pos < n && resp[pos] == 0) ? (pos + 1) : 0;
}

static int dns_a_live(const char *host, uint32_t dns_ip_be, int recursive, int *got_reply) {
    uint8_t pkt[256];
    memset(pkt, 0, sizeof(pkt));
    uint8_t txid[2] = {0xBD, 0x01};
    csprng_bytes(txid, 2);
    pkt[0] = txid[0]; pkt[1] = txid[1];
    // RD=0 for direct authoritative Cloudflare NS probes (zero 60s negative-cache poisoning!).
    pkt[2] = recursive ? 0x01 : 0x00;
    pkt[3] = 0x00;
    pkt[4] = 0x00; pkt[5] = 0x01;
    int pos = 12;
    const char *p = host;
    while (*p && pos < 230) {
        const char *dot = strchr(p, '.');
        size_t len = dot ? (size_t)(dot - p) : strlen(p);
        if (len == 0 || len > 63 || pos + 1 + (int)len > 235) return 0;
        pkt[pos++] = (uint8_t)len;
        memcpy(pkt + pos, p, len);
        pos += (int)len;
        if (!dot) break;
        p = dot + 1;
    }
    pkt[pos++] = 0;
    pkt[pos++] = 0; pkt[pos++] = 1;
    pkt[pos++] = 0; pkt[pos++] = 1;

    SOCKET s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (s == INVALID_SOCKET) return 0;
    DWORD tv = 900;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (const char *)&tv, sizeof(tv));
    struct sockaddr_in dst, src;
    memset(&dst, 0, sizeof(dst));
    dst.sin_family = AF_INET;
    dst.sin_port = htons(53);
    dst.sin_addr.s_addr = dns_ip_be;
    sendto(s, (const char *)pkt, pos, 0, (struct sockaddr *)&dst, sizeof(dst));
    uint8_t resp[512];
    int slen = sizeof(src);
    int n = recvfrom(s, (char *)resp, sizeof(resp), 0, (struct sockaddr *)&src, &slen);
    closesocket(s);
    if (n < 12 || src.sin_addr.s_addr != dns_ip_be || ntohs(src.sin_port) != 53) return 0;
    if (resp[0] != txid[0] || resp[1] != txid[1] || (resp[2] & 0x80u) == 0) return 0;
    if (got_reply) *got_reply = 1;
    int rcode = resp[3] & 0x0F;
    int qdcount = ((int)resp[4] << 8) | (int)resp[5];
    int ancount = ((int)resp[6] << 8) | (int)resp[7];
    if (rcode != 0 || qdcount != 1 || ancount <= 0) return 0;
    int rpos = dns_qname_matches(resp, n, 12, host);
    if (rpos == 0 || rpos + 4 > n) return 0;
    rpos += 4; // skip QTYPE + QCLASS
    for (int i = 0; i < ancount && rpos < n; i++) {
        rpos = dns_skip_name(resp, n, rpos);
        if (rpos < 0 || rpos + 10 > n) break;
        int rtype = ((int)resp[rpos] << 8) | (int)resp[rpos + 1];
        int rclass = ((int)resp[rpos + 2] << 8) | (int)resp[rpos + 3];
        int rdlen = ((int)resp[rpos + 8] << 8) | (int)resp[rpos + 9];
        rpos += 10;
        if (rpos + rdlen > n) break;
        if (rtype == 1 && rclass == 1 && rdlen == 4) {
            uint32_t ip = ((uint32_t)resp[rpos] << 24) | ((uint32_t)resp[rpos + 1] << 16)
                        | ((uint32_t)resp[rpos + 2] << 8) | (uint32_t)resp[rpos + 3];
            if (ip != 0) return 1;
        }
        rpos += rdlen;
    }
    return 0;
}

static int dns_getaddrinfo_live(const char *host) {
    struct addrinfo hints, *res = NULL;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(host, "443", &hints, &res) == 0 && res) {
        freeaddrinfo(res);
        return 1;
    }
    return 0;
}

static DWORD WINAPI wait_wan_dns_thread(LPVOID param) {
    WanDnsCtx *ctx = (WanDnsCtx *)param;
    if (!ctx) return 0;
    HWND target = ctx->target;
    LONG gen = ctx->gen;
    char host[160];
    snprintf(host, sizeof(host), "%s", ctx->host);
    free(ctx);

    WSADATA wsa;
    int wsa_ok = (WSAStartup(MAKEWORD(2, 2), &wsa) == 0);
    int resolved = 0;
    static const uint32_t AUTH_NS[4] = {
        0xAC4021BFu, // 172.64.33.191  (kevin.ns.cloudflare.com)
        0x6CA2C0C1u, // 108.162.192.193 (marjory.ns.cloudflare.com)
        0xADF53BBFu, // 173.245.59.191 (kevin.ns.cloudflare.com)
        0xADF53AC1u  // 173.245.58.193 (marjory.ns.cloudflare.com)
    };
    Sleep(800);
    int auth_live = 0, any_udp_reply = 0;
    for (int i = 0; i < 42 && !auth_live; i++) {
        if (!IsWindow(target) || InterlockedCompareExchange(&g_app.wan_gen, 0, 0) != gen) break;
        if (wsa_ok && dns_a_live(host, htonl(AUTH_NS[i & 3]), 0, &any_udp_reply)) {
            auth_live = 1;
            break;
        }
        // Corporate/ISP firewall blocking raw UDP/53 -> fall back to OS getaddrinfo after first 4 probes
        if (!any_udp_reply && i >= 4 && wsa_ok && dns_getaddrinfo_live(host)) {
            resolved = 1;
            Sleep(1200);
            break;
        }
        Sleep(850);
    }
    if (auth_live && !resolved) {
        int rec_reply = 0;
        for (int i = 0; i < 10; i++) {
            if (!IsWindow(target) || InterlockedCompareExchange(&g_app.wan_gen, 0, 0) != gen) break;
            if (wsa_ok && (dns_a_live(host, htonl(0x01010101u), 1, &rec_reply)
                    || dns_a_live(host, htonl(0x08080808u), 1, &rec_reply)
                    || (!rec_reply && dns_getaddrinfo_live(host)))) {
                resolved = 1;
                Sleep(1200);
                break;
            }
            Sleep(900);
        }
    }
    if (wsa_ok) WSACleanup();
    if (IsWindow(target) && InterlockedCompareExchange(&g_app.wan_gen, 0, 0) == gen) {
        PostMessageW(target, WM_WAN_LIVE, (WPARAM)resolved, (LPARAM)gen);
    }
    return 0;
}

static int semver_is_newer(const char *latest, const char *cur) {
    if (!latest || !cur) return 0;
    if (*latest == 'v' || *latest == 'V') latest++;
    if (*cur == 'v' || *cur == 'V') cur++;
    int lmaj = 0, lmin = 0, lpat = 0, cmaj = 0, cmin = 0, cpat = 0;
    if (sscanf(latest, "%d.%d.%d", &lmaj, &lmin, &lpat) < 2) return 0;
    if (sscanf(cur, "%d.%d.%d", &cmaj, &cmin, &cpat) < 2) return 0;
    if (lmaj != cmaj) return lmaj > cmaj;
    if (lmin != cmin) return lmin > cmin;
    return lpat > cpat;
}

static void cleanup_old_exe(void) {
    wchar_t cur[MAX_PATH], oldp[MAX_PATH];
    DWORD n = GetModuleFileNameW(NULL, cur, MAX_PATH);
    if (n > 0 && n + 5 < MAX_PATH) {
        _snwprintf(oldp, MAX_PATH, L"%ls.old", cur);
        DeleteFileW(oldp);
    }
}

static DWORD WINAPI check_update_thread(LPVOID param) {
    HWND target = (HWND)param;
    SECURITY_ATTRIBUTES sa = { sizeof(sa), NULL, TRUE };
    HANDLE r = NULL, w = NULL;
    if (!CreatePipe(&r, &w, &sa, 0)) return 0;
    SetHandleInformation(r, HANDLE_FLAG_INHERIT, 0);

    wchar_t cmd[512];
    _snwprintf(cmd, 512,
        L"curl.exe -fsSL --max-time 6 -H \"User-Agent: BloodDesk/%hs\" https://api.github.com/repos/%hs/releases/latest",
        BD_CUR_VERSION, BD_REPO_SLUG);

    STARTUPINFOW si;
    PROCESS_INFORMATION pi;
    memset(&si, 0, sizeof(si));
    memset(&pi, 0, sizeof(pi));
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    si.hStdOutput = w;
    si.hStdError = w;
    si.wShowWindow = SW_HIDE;

    char buf[8192];
    size_t total = 0;
    if (CreateProcessW(NULL, cmd, NULL, NULL, TRUE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
        CloseHandle(w);
        w = NULL;
        DWORD got = 0;
        while (total + 1 < sizeof(buf) && ReadFile(r, buf + total, (DWORD)(sizeof(buf) - 1 - total), &got, NULL) && got > 0) {
            total += got;
        }
        if (WaitForSingleObject(pi.hProcess, 7000) == WAIT_TIMEOUT) {
            TerminateProcess(pi.hProcess, 1);
            WaitForSingleObject(pi.hProcess, 1000);
        }
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
    if (w) CloseHandle(w);
    CloseHandle(r);
    buf[total] = '\0';

    const char *p = strstr(buf, "\"tag_name\"");
    if (p) {
        const char *q1 = strchr(p + 10, '"');
        if (q1) {
            q1++;
            const char *q2 = strchr(q1, '"');
            if (q2 && q2 > q1 && (size_t)(q2 - q1) < sizeof(g_app.update_tag)) {
                char tag[32];
                size_t tl = (size_t)(q2 - q1);
                memcpy(tag, q1, tl);
                tag[tl] = '\0';
                // Only allow strict semver tag chars before trusting into URL
                int safe = 1;
                for (size_t i = 0; i < tl; i++) {
                    char c = tag[i];
                    if (!((c >= '0' && c <= '9') || c == '.' || c == 'v' || c == 'V')) { safe = 0; break; }
                }
                if (safe && semver_is_newer(tag, BD_CUR_VERSION)) {
                    snprintf(g_app.update_tag, sizeof(g_app.update_tag), "%s", tag);
                    g_app.update_avail = 1;
                    if (IsWindow(target)) PostMessageW(target, WM_UPD_READY, 0, 0);
                }
            }
        }
    }
    return 0;
}

static DWORD WINAPI apply_update_thread(LPVOID param) {
    HWND target = (HWND)param;
    char tag[32];
    snprintf(tag, sizeof(tag), "%s", g_app.update_tag);
    wchar_t cur_exe[MAX_PATH], new_exe[MAX_PATH], old_exe[MAX_PATH];
    DWORD n = GetModuleFileNameW(NULL, cur_exe, MAX_PATH);
    if (n == 0 || n + 6 >= MAX_PATH) {
        if (IsWindow(target)) PostMessageW(target, WM_UPD_DONE, 0, 0);
        return 0;
    }
    _snwprintf(new_exe, MAX_PATH, L"%ls.new", cur_exe);
    _snwprintf(old_exe, MAX_PATH, L"%ls.old", cur_exe);
    DeleteFileW(new_exe);

    wchar_t cmd[768];
    _snwprintf(cmd, 768,
        L"curl.exe -fsSL --max-time 90 -o \"%ls\" https://github.com/%hs/releases/download/%hs/blooddesk-windows-x86_64.exe",
        new_exe, BD_REPO_SLUG, tag);

    STARTUPINFOW si;
    PROCESS_INFORMATION pi;
    memset(&si, 0, sizeof(si));
    memset(&pi, 0, sizeof(pi));
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;

    int ok = 0;
    if (CreateProcessW(NULL, cmd, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
        DWORD wr = WaitForSingleObject(pi.hProcess, 95000);
        DWORD code = 1;
        if (wr == WAIT_TIMEOUT) {
            TerminateProcess(pi.hProcess, 1);
            WaitForSingleObject(pi.hProcess, 2000);
        } else {
            GetExitCodeProcess(pi.hProcess, &code);
        }
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        if (code == 0 && verify_pe_file(new_exe, 500000LL)) ok = 1;
    }

    if (ok) {
        // Ask the UI thread to stop child processes safely (no cross-thread stop_child race!)
        if (g_app.upd_stop_evt && IsWindow(target)) {
            ResetEvent(g_app.upd_stop_evt);
            if (PostMessageW(target, WM_UPD_STOP_CHILDREN, 0, 0)) {
                WaitForSingleObject(g_app.upd_stop_evt, 5000);
            }
        }
        DeleteFileW(old_exe);
        if (MoveFileExW(cur_exe, old_exe, MOVEFILE_REPLACE_EXISTING) &&
            MoveFileExW(new_exe, cur_exe, MOVEFILE_REPLACE_EXISTING)) {
            STARTUPINFOW rsi;
            PROCESS_INFORMATION rpi;
            memset(&rsi, 0, sizeof(rsi));
            memset(&rpi, 0, sizeof(rpi));
            rsi.cb = sizeof(rsi);
            if (CreateProcessW(cur_exe, NULL, NULL, NULL, FALSE, 0, NULL, NULL, &rsi, &rpi)) {
                CloseHandle(rpi.hProcess);
                CloseHandle(rpi.hThread);
                if (IsWindow(target)) PostMessageW(target, WM_UPD_DONE, 1, 0);
                return 0;
            }
        }
    }

    DeleteFileW(new_exe);
    if (IsWindow(target)) PostMessageW(target, WM_UPD_DONE, 0, 0);
    return 0;
}

static void start_internet_default(void) {
    wchar_t cf_path[MAX_PATH];
    get_data_path_w(L"cloudflared.exe", cf_path);
    if (GetFileAttributesW(cf_path) != INVALID_FILE_ATTRIBUTES) {
        launch_cloudflared_now();
    } else {
        g_app.wan_connecting = 1;
        HANDLE th = CreateThread(NULL, 0, download_cf_thread, (LPVOID)g_app.hwnd, 0, NULL);
        if (th) CloseHandle(th);
    }
}

static void handle_host_line(const char *line) {
    if (strncmp(line, "BDK_GUI|", 8) == 0) {
        const char *p = line + 8;
        while (*p) {
            const char *bar = strchr(p, '|');
            size_t len = bar ? (size_t)(bar - p) : strlen(p);
            if (len > 3 && strncmp(p, "id=", 3) == 0) {
                size_t n = len - 3; if (n > 31) n = 31;
                memcpy(g_app.device_id, p + 3, n); g_app.device_id[n] = '\0';
            } else if (len > 4 && strncmp(p, "pin=", 4) == 0) {
                size_t n = len - 4; if (n > 15) n = 15;
                memcpy(g_app.pin, p + 4, n); g_app.pin[n] = '\0';
            } else if (len > 5 && strncmp(p, "code=", 5) == 0) {
                size_t n = len - 5; if (n > 127) n = 127;
                memcpy(g_app.pair_code, p + 5, n); g_app.pair_code[n] = '\0';
            } else if (len > 4 && strncmp(p, "url=", 4) == 0) {
                size_t n = len - 4; if (n > 255) n = 255;
                memcpy(g_app.web_url, p + 4, n); g_app.web_url[n] = '\0';
            } else if (len >= 3 && strncmp(p, "ts=", 3) == 0) {
                size_t n = len - 3; if (n > 47) n = 47;
                memcpy(g_app.ts_ip, p + 3, n); g_app.ts_ip[n] = '\0';
            } else if (len >= 7 && strncmp(p, "tscode=", 7) == 0) {
                size_t n = len - 7; if (n > 63) n = 63;
                memcpy(g_app.ts_code, p + 7, n); g_app.ts_code[n] = '\0';
            } else if (len > 3 && strncmp(p, "qr=", 3) == 0) {
                const char *colon = memchr(p + 3, ':', len - 3);
                if (colon) {
                    int sz = atoi(p + 3);
                    if (sz >= 21 && sz <= 45) {
                        const char *bits = colon + 1;
                        size_t blen = (size_t)((p + len) - bits);
                        if (blen >= (size_t)(sz * sz)) {
                            g_app.qr_size = sz;
                            for (int i = 0; i < sz * sz; i++) g_app.qr_mods[i] = (bits[i] == '1') ? 1 : 0;
                        }
                    }
                }
            }
            if (!bar) break;
            p = bar + 1;
        }
        if (g_app.fast_poll && g_app.qr_size > 0) {
            g_app.fast_poll = 0;
            SetTimer(g_app.hwnd, ID_TIMER_POLL, 60, NULL);
        }
        InvalidateRect(g_app.hwnd, NULL, FALSE);
    } else if (strstr(line, "Viewer authenticated")) {
        g_app.viewer_connected = 1;
        InvalidateRect(g_app.hwnd, NULL, FALSE);
    } else if (strstr(line, "Viewer disconnected")) {
        g_app.viewer_connected = 0;
        if (g_app.wan_restart_pending) {
            g_app.wan_restart_pending = 0;
            start_host_process();
        }
        InvalidateRect(g_app.hwnd, NULL, FALSE);
    }
}

static void poll_pipes(void) {
    char chunk[1024];
    DWORD avail = 0;

    while (g_app.host_stdout_r && PeekNamedPipe(g_app.host_stdout_r, NULL, 0, NULL, &avail, NULL) && avail > 0) {
        DWORD got = 0;
        if (!ReadFile(g_app.host_stdout_r, chunk, sizeof(chunk) - 1, &got, NULL) || got == 0) break;
        for (DWORD i = 0; i < got; i++) {
            char c = chunk[i];
            if (c == '\n' || c == '\r') {
                if (g_app.host_line_len > 0) {
                    g_app.host_line_buf[g_app.host_line_len] = '\0';
                    handle_host_line(g_app.host_line_buf);
                    g_app.host_line_len = 0;
                }
            } else if (g_app.host_line_len < (int)sizeof(g_app.host_line_buf) - 1) {
                g_app.host_line_buf[g_app.host_line_len++] = c;
            }
        }
    }

    while (g_app.cf_stderr_r && PeekNamedPipe(g_app.cf_stderr_r, NULL, 0, NULL, &avail, NULL) && avail > 0) {
        DWORD got = 0;
        if (!ReadFile(g_app.cf_stderr_r, chunk, sizeof(chunk) - 1, &got, NULL) || got == 0) break;
        for (DWORD i = 0; i < got; i++) {
            char c = chunk[i];
            if (c == '\n' || c == '\r') {
                if (!g_app.cf_line_overflow && g_app.cf_line_len > 0) {
                    g_app.cf_line_buf[g_app.cf_line_len] = '\0';
                    const char *scan = g_app.cf_line_buf;
                    while (!g_app.wan_host[0] && (scan = strstr(scan, "https://")) != NULL) {
                        const char *sub = scan + 8;
                        const char *cf = strstr(sub, ".trycloudflare.com");
                        if (cf) {
                            size_t slen = (size_t)(cf - sub);
                            char after = cf[18];
                            int delim_ok = (after == '\0' || after == '/' || after == ':' ||
                                            after == ' ' || after == '\t' || after == '"' || after == '\'');
                            int chars_ok = (slen >= 4 && slen <= 80 && sub[0] != '-' && sub[slen - 1] != '-' &&
                                            !(slen == 3 && _strnicmp(sub, "api", 3) == 0));
                            for (size_t k = 0; chars_ok && k < slen; k++) {
                                char ch = sub[k];
                                if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                                      (ch >= '0' && ch <= '9') || ch == '-')) {
                                    chars_ok = 0;
                                }
                            }
                            if (chars_ok && delim_ok && slen + 18u < sizeof(g_app.wan_host)) {
                                memcpy(g_app.wan_host, sub, slen + 18u);
                                g_app.wan_host[slen + 18u] = '\0';
                                break;
                            }
                        }
                        scan += 8;
                    }
                    if (!g_app.wan_registered && g_app.wan_host[0] && strstr(g_app.cf_line_buf, "Registered tunnel connection")) {
                        g_app.wan_registered = 1;
                        WanDnsCtx *dctx = (WanDnsCtx *)malloc(sizeof(WanDnsCtx));
                        if (dctx) {
                            dctx->target = g_app.hwnd;
                            dctx->gen = InterlockedCompareExchange(&g_app.wan_gen, 0, 0);
                            snprintf(dctx->host, sizeof(dctx->host), "%s", g_app.wan_host);
                            HANDLE th = CreateThread(NULL, 0, wait_wan_dns_thread, (LPVOID)dctx, 0, NULL);
                            if (th) CloseHandle(th);
                            else free(dctx);
                        }
                    }
                }
                g_app.cf_line_len = 0;
                g_app.cf_line_overflow = 0;
            } else if (!g_app.cf_line_overflow) {
                if (g_app.cf_line_len < (int)sizeof(g_app.cf_line_buf) - 1) {
                    g_app.cf_line_buf[g_app.cf_line_len++] = c;
                } else {
                    g_app.cf_line_overflow = 1;
                }
            }
        }
    }

    if (g_app.host_pi.hProcess && WaitForSingleObject(g_app.host_pi.hProcess, 0) == WAIT_OBJECT_0) {
        stop_child(&g_app.host_pi, &g_app.host_stdout_r);
        g_app.host_running = 0;
        g_app.viewer_connected = 0;
        if (g_app.qr_size == 0) show_toast(L()->st_conn);
        InvalidateRect(g_app.hwnd, NULL, FALSE);
    }

    if (g_app.cf_pi.hProcess && WaitForSingleObject(g_app.cf_pi.hProcess, 0) == WAIT_OBJECT_0) {
        // Tunnel process exited unexpectedly -> exponential backoff auto-relaunch!
        stop_child(&g_app.cf_pi, &g_app.cf_stderr_r);
        g_app.wan_ready = 0;
        g_app.wan_registered = 0;
        if (g_app.wan_retries < 5) {
            DWORD delay = 2000u << (g_app.wan_retries < 5 ? g_app.wan_retries : 4);
            g_app.wan_retries++;
            g_app.cf_next_launch_tick = GetTickCount() + delay;
        } else {
            g_app.wan_connecting = 0;
        }
        InvalidateRect(g_app.hwnd, NULL, FALSE);
    }

    if (!g_app.cf_pi.hProcess && g_app.cf_next_launch_tick != 0 &&
        (int32_t)(GetTickCount() - g_app.cf_next_launch_tick) >= 0) {
        g_app.cf_next_launch_tick = 0;
        launch_cloudflared_now();
        InvalidateRect(g_app.hwnd, NULL, FALSE);
    }

    if (g_app.toast_msg[0] && GetTickCount() > g_app.toast_until) {
        g_app.toast_msg[0] = '\0';
        InvalidateRect(g_app.hwnd, NULL, FALSE);
    }
}

static int b32_val(char c) {
    if (c >= 'a' && c <= 'z') c -= 32;
    if (c == 'O') return 0;
    if (c == 'I' || c == 'L') return 1;
    const char *a = "0123456789ABCDEFGHJKMNPQRSTVWXYZ";
    const char *p = strchr(a, c);
    return p ? (int)(p - a) : -1;
}

static uint16_t bdk_crc16_ccitt(const uint8_t *data, size_t len) {
    uint16_t crc = 0xFFFFu;
    for (size_t i = 0; i < len; i++) {
        crc ^= (uint16_t)((uint16_t)data[i] << 8);
        for (int b = 0; b < 8; b++) crc = (crc & 0x8000u) ? (uint16_t)((crc << 1) ^ 0x1021u) : (uint16_t)(crc << 1);
    }
    return crc;
}

static int decode_lan20_code(const char *compact, char *out_host, size_t host_cap, uint16_t *out_port, uint32_t *out_pin) {
    uint8_t raw[12] = {0};
    uint32_t acc = 0;
    int bits = 0, out_i = 0;
    for (int i = 0; i < 20; i++) {
        int v = b32_val(compact[i]);
        if (v < 0) return 0;
        acc = (acc << 5) | (uint32_t)v;
        bits += 5;
        if (bits >= 8 && out_i < 12) {
            bits -= 8;
            raw[out_i++] = (uint8_t)((acc >> bits) & 0xFF);
        }
    }
    uint16_t want = (uint16_t)(((uint16_t)raw[10] << 8) | raw[11]);
    if (bdk_crc16_ccitt(raw, 10) != want) return 0;
    uint16_t port = (uint16_t)(((uint16_t)raw[4] << 8) | raw[5]);
    uint32_t pin = ((uint32_t)raw[6] << 24) | ((uint32_t)raw[7] << 16) | ((uint32_t)raw[8] << 8) | raw[9];
    if (port == 0 || pin > 999999999u) return 0; // older hosts accept PINs of up to 9 digits
    snprintf(out_host, host_cap, "%u.%u.%u.%u", raw[0], raw[1], raw[2], raw[3]);
    *out_port = port;
    *out_pin = pin;
    return 1;
}

static int is_wan_host_char(int v) {
    return (v >= 'A' && v <= 'Z') || (v >= 'a' && v <= 'z') || (v >= '0' && v <= '9') ||
           v == '.' || v == '-' || v == ':' || v == '[' || v == ']';
}

// Decodes a WAN pairing code ("W..."): mode bit, 6-bit length, 20-bit PIN, host name, 10-bit CRC.
// Mode 1 restricts output strictly to host/port chars so a crafted code cannot inject CLI arguments.
static int decode_wan_code(const char *compact, int cn, char *out_host, size_t host_cap, uint32_t *out_pin) {
    if (cn <= 8 || compact[0] != 'W') return 0;
    uint8_t bits[640] = {0};
    int nb = 0;
    for (int i = 1; i < cn && nb + 5 <= 640; i++) {
        int v = b32_val(compact[i]);
        if (v < 0) return 0;
        for (int b = 4; b >= 0; b--) bits[nb++] = (uint8_t)((v >> b) & 1);
    }
    if (nb < 37) return 0;
    int mode = bits[0], tlen = 0;
    for (int i = 0; i < 6; i++) tlen = (tlen << 1) | bits[1 + i];
    uint32_t pin = 0;
    for (int i = 0; i < 20; i++) pin = (pin << 1) | bits[7 + i];
    int width = mode ? 8 : 5, pos = 27, end = pos + tlen * width;
    if (tlen <= 0 || tlen >= 64 || pin > 999999u || end + 10 > nb) return 0;
    uint8_t packed[80] = {0};
    for (int i = 0; i < end; i++) packed[i >> 3] |= (uint8_t)(bits[i] << (7 - (i & 7)));
    uint32_t got = 0;
    for (int i = 0; i < 10; i++) got = (got << 1) | bits[end + i];
    if (got != (bdk_crc16_ccitt(packed, (size_t)(end + 7) / 8u) & 0x03FFu)) return 0;
    char name[64] = {0};
    for (int i = 0; i < tlen; i++) {
        int v = 0;
        for (int b = 0; b < width; b++) v = (v << 1) | bits[pos++];
        if (mode ? !is_wan_host_char(v) : (v > 26)) return 0;
        name[i] = mode ? (char)v : (v == 26 ? '-' : (char)('a' + v));
    }
    snprintf(out_host, host_cap, "%s%s", name, strchr(name, '.') || strchr(name, ':') ? "" : ".trycloudflare.com");
    *out_pin = pin;
    return 1;
}

static int extract_9digit_id(const char *s, char out[16]) {
    int n = 0;
    for (const char *p = s; *p; p++) {
        if (*p == ' ' || *p == '-') continue;
        if (*p < '0' || *p > '9') return 0;
        if (n >= 9) return 0;
        out[n++] = *p;
    }
    out[n] = '\0';
    return n == 9;
}

static int start_relay_bridge_and_wait(const char *digits9, uint16_t listen_port) {
    char first_relay[192] = {0};
    const char *comma = strchr(g_app.relay, ',');
    size_t rlen = comma ? (size_t)(comma - g_app.relay) : strlen(g_app.relay);
    while (rlen > 0 && (g_app.relay[rlen - 1] == ' ' || g_app.relay[rlen - 1] == '\t')) rlen--;
    const char *rs = g_app.relay;
    while (rlen > 0 && (*rs == ' ' || *rs == '\t')) { rs++; rlen--; }
    if (rlen == 0 || rlen >= sizeof(first_relay)) return 0;
    char raw_first[192];
    memcpy(raw_first, rs, rlen);
    raw_first[rlen] = '\0';
    sanitize_cli_arg(first_relay, sizeof(first_relay), raw_first);
    if (!first_relay[0]) return 0;

    stop_child(&g_app.relay_pi, NULL);

    wchar_t exe[MAX_PATH], wdig[16] = {0}, wrel[192] = {0}, wrk[128] = {0}, cmd[640];
    if (GetModuleFileNameW(NULL, exe, MAX_PATH) == 0) return 0;
    MultiByteToWideChar(CP_UTF8, 0, digits9, -1, wdig, 16);
    MultiByteToWideChar(CP_UTF8, 0, first_relay, -1, wrel, 192);
    _snwprintf(cmd, 640, L"\"%ls\" connect --id \"%ls\" --server \"%ls\" --listen %u",
        exe, wdig, wrel, (unsigned)listen_port);

    if (g_app.relay_key[0]) {
        MultiByteToWideChar(CP_UTF8, 0, g_app.relay_key, -1, wrk, 128);
        SetEnvironmentVariableW(L"BDK_RELAY_KEY", wrk);
    } else {
        SetEnvironmentVariableW(L"BDK_RELAY_KEY", NULL);
    }

    STARTUPINFOW si;
    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    int started = CreateProcessW(NULL, cmd, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &g_app.relay_pi) ? 1 : 0;
    SetEnvironmentVariableW(L"BDK_RELAY_KEY", NULL);
    SecureZeroMemory(wrk, sizeof(wrk));
    if (!started) return 0;

    // Poll local relay bridge port briefly (up to ~1.5 s) so viewer connects on first attempt.
    WSADATA wsa;
    int wsa_ok = (WSAStartup(MAKEWORD(2, 2), &wsa) == 0);
    int ready = 0;
    if (wsa_ok) {
        struct sockaddr_in sa;
        memset(&sa, 0, sizeof(sa));
        sa.sin_family = AF_INET;
        sa.sin_port = htons(listen_port);
        sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        for (int i = 0; i < 25; i++) {
            if (WaitForSingleObject(g_app.relay_pi.hProcess, 0) == WAIT_OBJECT_0) break;
            SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
            if (s != INVALID_SOCKET) {
                if (connect(s, (struct sockaddr *)&sa, sizeof(sa)) == 0) {
                    closesocket(s);
                    ready = 1;
                    break;
                }
                closesocket(s);
            }
            Sleep(60);
        }
        WSACleanup();
    }
    return ready;
}

static void open_remote_target(const char *raw_in) {
    char s[256];
    snprintf(s, sizeof(s), "%s", raw_in);
    char *p = s;
    while (*p == ' ' || *p == '\t') p++;
    size_t len = strlen(p);
    while (len > 0 && (p[len - 1] == ' ' || p[len - 1] == '\r' || p[len - 1] == '\n')) p[--len] = '\0';
    if (len == 0) { show_toast(L()->t_paste_code); return; }

    char url[320] = {0};
    char digits9[16] = {0};
    if (extract_9digit_id(p, digits9)) {
        if (!g_app.relay[0]) {
            show_toast(L()->t_no_relay);
            return;
        }
        if (!start_relay_bridge_and_wait(digits9, 21119)) {
            stop_child(&g_app.relay_pi, NULL);
            show_toast(L()->t_relay_fail);
            return;
        }
        snprintf(url, sizeof(url), "http://127.0.0.1:21119");
    } else if (_strnicmp(p, "http://", 7) == 0 || _strnicmp(p, "https://", 8) == 0 ||
        _strnicmp(p, "ws://", 5) == 0 || _strnicmp(p, "wss://", 6) == 0 ||
        _strnicmp(p, "blooddesk://", 12) == 0) {
        snprintf(url, sizeof(url), "%s", p);
    } else if (_strnicmp(p, "bdk@", 4) == 0) {
        // Copy host out without mutating `p` so recents keep `#pin`.
        const char *hash = strchr(p + 4, '#');
        char host[256];
        int hlen = hash ? (int)(hash - (p + 4)) : (int)strlen(p + 4);
        if (hlen <= 0 || hlen >= (int)sizeof(host)) { show_toast(L()->t_paste_code); return; }
        snprintf(host, sizeof(host), "%.*s", hlen, p + 4);
        const char *pin_part = hash ? (hash + 1) : "";
        if (_strnicmp(pin_part, "pin=", 4) == 0) pin_part += 4;
        snprintf(url, sizeof(url), "https://%s%s/%s%s", host,
            (strchr(host, '.') || strchr(host, ':')) ? "" : ".trycloudflare.com",
            (hash && *pin_part) ? "#pin=" : "", pin_part);
    } else {
        char clean[128];
        int cn = 0;
        for (size_t i = 0; i < len && cn < 120; i++) {
            if (p[i] != ' ' && p[i] != '-') clean[cn++] = (p[i] >= 'a' && p[i] <= 'z') ? (char)(p[i] - 32) : p[i];
        }
        clean[cn] = '\0';
        const char *c12 = (cn == 15 && strncmp(clean, "BDK", 3) == 0) ? (clean + 3) : clean;
        if ((cn == 12 || c12 != clean) && !strchr(p, '.') && !strchr(p, ':')) {
            uint64_t v60 = 0;
            int ok = 1;
            for (int i = 0; i < 12; i++) {
                int v = b32_val(c12[i]);
                if (v < 0) { ok = 0; break; }
                v60 = (v60 << 5) | (uint64_t)v;
            }
            uint32_t pin12 = (uint32_t)((v60 >> 8) & 0xFFFFFu);
            uint8_t chk[7] = { (uint8_t)(v60 >> 52), (uint8_t)(v60 >> 44), (uint8_t)(v60 >> 36), (uint8_t)(v60 >> 28),
                               (uint8_t)(pin12 >> 16), (uint8_t)(pin12 >> 8), (uint8_t)pin12 };
            if (ok && pin12 <= 999999u && (bdk_crc16_ccitt(chk, 7) & 0xFFu) == (uint32_t)(v60 & 0xFFu)) {
                snprintf(url, sizeof(url), "http://%u.%u.%u.%u:21118/#pin=%06u",
                    (unsigned)chk[0], (unsigned)chk[1], (unsigned)chk[2], (unsigned)chk[3], (unsigned)pin12);
            }
        } else if ((cn == 20 || (cn == 23 && strncmp(clean, "BDK", 3) == 0)) && !strchr(p, '.') && !strchr(p, ':')) {
            const char *c20 = (cn == 23) ? (clean + 3) : clean;
            char h20[64]; uint16_t p20 = 0; uint32_t pin20 = 0;
            if (decode_lan20_code(c20, h20, sizeof(h20), &p20, &pin20)) {
                snprintf(url, sizeof(url), "%s://%s:%u/#pin=%06u",
                    (p20 == 443) ? "https" : "http", h20, (unsigned)p20, pin20);
            }
        }
        char wan_host[96]; uint32_t wan_pin = 0;
        if (!url[0] && !strchr(p, '.') && !strchr(p, ':') &&
            decode_wan_code(clean, cn, wan_host, sizeof(wan_host), &wan_pin)) {
            snprintf(url, sizeof(url), "https://%s/#pin=%06u", wan_host, (unsigned)wan_pin);
        }
        if (!url[0]) {
            const char *c1 = strchr(p, ':');
            int multi_colon = (c1 != NULL && strchr(c1 + 1, ':') != NULL);
            if (multi_colon && p[0] != '[') {
                snprintf(url, sizeof(url), "http://[%s]:21118", p);
            } else if (c1) {
                snprintf(url, sizeof(url), "http://%s", p);
            } else {
                snprintf(url, sizeof(url), "http://%s:21118", p);
            }
        }
    }

    char safe_url[320];
    sanitize_cli_arg(safe_url, sizeof(safe_url), url);
    if (!safe_url[0]) { show_toast(L()->t_paste_code); return; }

    add_recent(p);
    // Launch native GPU viewer (`blooddesk view "<url>"`) for <5 ms PC-to-PC latency & global Alt+Tab/Win!
    wchar_t exe[MAX_PATH], wurl[320], cmd[640];
    int launched = 0;
    if (GetModuleFileNameW(NULL, exe, MAX_PATH) > 0 &&
        MultiByteToWideChar(CP_UTF8, 0, safe_url, -1, wurl, 320) > 0) {
        _snwprintf(cmd, 640, L"\"%ls\" view \"%ls\"", exe, wurl);
        STARTUPINFOW si;
        PROCESS_INFORMATION pi;
        memset(&si, 0, sizeof(si));
        memset(&pi, 0, sizeof(pi));
        si.cb = sizeof(si);
        if (CreateProcessW(NULL, cmd, NULL, NULL, FALSE, DETACHED_PROCESS, NULL, NULL, &si, &pi)) {
            CloseHandle(pi.hProcess);
            CloseHandle(pi.hThread);
            launched = 1;
        }
    }
    if (!launched && (_strnicmp(safe_url, "http://", 7) == 0 || _strnicmp(safe_url, "https://", 8) == 0)) {
        ShellExecuteA(NULL, "open", safe_url, NULL, NULL, SW_SHOWNORMAL);
    }
    show_toast(L()->t_opening);
    InvalidateRect(g_app.hwnd, NULL, FALSE);
}

static void ensure_backbuffer(int w, int h) {
    if (w <= 0 || h <= 0) return;
    if (g_app.mem_dc && g_app.w == w && g_app.h == h) return;
    if (g_app.dib) { DeleteObject(g_app.dib); g_app.dib = NULL; }
    if (!g_app.mem_dc) g_app.mem_dc = CreateCompatibleDC(NULL);
    BITMAPINFO bmi;
    memset(&bmi, 0, sizeof(bmi));
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    g_app.dib = CreateDIBSection(g_app.mem_dc, &bmi, DIB_RGB_COLORS, (void **)&g_app.px, NULL, 0);
    SelectObject(g_app.mem_dc, g_app.dib);
    g_app.w = w;
    g_app.h = h;
}

static void layout_rename_control(void) {
    if (!g_app.edit_rename) return;
    if (g_app.edit_recent_idx < 0 || g_app.edit_recent_idx >= g_app.recent_count) {
        ShowWindow(g_app.edit_rename, SW_HIDE);
        return;
    }
    RECT cr;
    GetClientRect(g_app.hwnd, &cr);
    int W = cr.right, H = cr.bottom;
    int sb_w = dp(312);
    int mx = sb_w + dp(28);
    int mw = W - mx - dp(28);
    int cy0 = dp(372);
    int row_step = dp(50);
    int vis = (H - dp(20) - cy0) / row_step;
    if (vis < 1) vis = 1;
    int row_off = g_app.edit_recent_idx - g_app.recent_scroll;
    if (row_off < 0 || row_off >= vis) {
        ShowWindow(g_app.edit_rename, SW_HIDE);
        return;
    }
    int need_sb = (g_app.recent_count > vis);
    int rw = need_sb ? (mw - dp(10)) : mw;
    int cy = cy0 + row_off * row_step;
    int ew = rw - dp(168);
    if (ew < dp(80)) ew = dp(80);
    MoveWindow(g_app.edit_rename, mx + dp(12), cy + dp(12), ew, dp(20), TRUE);
    ShowWindow(g_app.edit_rename, SW_SHOW);
}

static void begin_rename_recent(int idx) {
    if (idx < 0 || idx >= g_app.recent_count || !g_app.edit_rename) return;
    if (g_app.edit_recent_idx >= 0) finish_rename_recent(1);
    int vis = g_app.recent_visible > 0 ? g_app.recent_visible : 1;
    if (idx < g_app.recent_scroll) g_app.recent_scroll = idx;
    else if (idx >= g_app.recent_scroll + vis) g_app.recent_scroll = idx - vis + 1;
    g_app.edit_recent_idx = idx;
    wchar_t wlabel[128] = {0};
    MultiByteToWideChar(CP_UTF8, 0, g_app.recents[idx].label, -1, wlabel, 128);
    SetWindowTextW(g_app.edit_rename, wlabel);
    layout_rename_control();
    SetFocus(g_app.edit_rename);
    SendMessageW(g_app.edit_rename, EM_SETSEL, 0, -1);
    InvalidateRect(g_app.hwnd, NULL, FALSE);
}

static void finish_rename_recent(int commit) {
    int idx = g_app.edit_recent_idx;
    if (idx < 0) return;
    g_app.edit_recent_idx = -1;
    if (commit && idx < g_app.recent_count && g_app.edit_rename) {
        wchar_t wbuf[128] = {0};
        GetWindowTextW(g_app.edit_rename, wbuf, 128);
        char utf8[256] = {0}, clean[64] = {0};
        WideCharToMultiByte(CP_UTF8, 0, wbuf, -1, utf8, sizeof(utf8), NULL, NULL);
        sanitize_label(clean, sizeof(clean), utf8);
        snprintf(g_app.recents[idx].label, 64, "%s", clean[0] ? clean : L()->remote_pc);
        save_recents();
        show_toast(L()->t_name_saved);
    }
    if (g_app.edit_rename) ShowWindow(g_app.edit_rename, SW_HIDE);
    InvalidateRect(g_app.hwnd, NULL, FALSE);
}

static void layout_edit_controls(void) {
    RECT cr;
    GetClientRect(g_app.hwnd, &cr);
    int W = cr.right;
    if (W < dp(420)) return;
    int sb_w = dp(312);
    int mx = sb_w + dp(28);
    int mw = W - mx - dp(28);

    if (g_app.edit_remote) {
        int btn_w = dp(104);
        int inp_w = mw - btn_w - dp(12);
        if (inp_w < dp(120)) inp_w = dp(120);
        MoveWindow(g_app.edit_remote, mx + dp(12), dp(72), inp_w - dp(24), dp(22), TRUE);
    }
    if (g_app.edit_pass) {
        int right_btns = g_app.has_unattended ? dp(156) : dp(88);
        int pw = mw - right_btns - dp(12);
        if (pw < dp(100)) pw = dp(100);
        MoveWindow(g_app.edit_pass, mx + dp(12), dp(211), pw - dp(24), dp(20), TRUE);
    }
    if (g_app.edit_relay) {
        int lbl_w = dp(52);
        int save_w = dp(76);
        int rx = mx + lbl_w;
        int rw = mw - lbl_w - save_w - dp(12);
        if (rw < dp(100)) rw = dp(100);
        MoveWindow(g_app.edit_relay, rx + dp(12), dp(289), rw - dp(24), dp(20), TRUE);
    }
    layout_rename_control();
}

static void set_focus_rect(FocusId id, int x, int y, int rw, int rh) {
    RECT *r = &g_app.focus_rc[id];
    r->left = x; r->top = y; r->right = x + rw; r->bottom = y + rh;
}

static void paint_app(HDC hdc) {
    RECT cr;
    GetClientRect(g_app.hwnd, &cr);
    int W = cr.right, H = cr.bottom;
    if (W < 64 || H < 64) return;
    ensure_backbuffer(W, H);
    g_app.hit_count = 0;
    memset(g_app.focus_rc, 0, sizeof(g_app.focus_rc));
    const LangPack *lp = L();

    int sb_w = dp(312);
    fill_rect(0, 0, W, H, C_BG);
    fill_rect(0, 0, sb_w, H, C_SIDEBAR);
    fill_rect(sb_w, 0, 1, H, C_BORDER);

    // ==================== LEFT PANEL: THIS PC (QUIET DARKROOM QR INSTRUMENT) ====================
    int sx = dp(24);
    int sw = sb_w - dp(48);

    draw_wordmark(sx, dp(20), dp(28));

    // Honest status dot: Amber while 4G tunnel is publishing so user never mistakes Wi-Fi-only QR for 4G!
    int has_ts = g_app.ts_ip[0] != '\0';
    int qr_live = g_app.qr_size > 0;
    uint32_t dot_c = g_app.viewer_connected ? C_CRIMSON_HI
        : (g_app.wan_ready || has_ts ? C_EMERALD : (qr_live && !g_app.wan_connecting ? C_EMERALD : C_AMBER));
    const char *st_txt = g_app.viewer_connected ? lp->st_session
        : (g_app.wan_ready ? lp->st_online
        : (has_ts ? lp->st_ts
        : (qr_live && g_app.wan_connecting ? "Wi-Fi · 4G..."
        : (qr_live ? lp->st_ready : lp->st_conn))));

    int st_tw = measure_text_utf8(st_txt, g_app.f_small);
    if (st_tw > dp(128)) st_tw = dp(128);
    int st_tx = sx + sw - st_tw;
    fill_circle((float)(st_tx - dp(8)), (float)dp(34), (float)dp(7) * 0.5f, dot_c);
    draw_text_utf8(st_txt, st_tx, dp(22), st_tw + dp(2), dp(24), g_app.f_small, C_SEC, DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

    // Precision darkroom QR instrument frame (nested 12px outer card -> 8px ivory QR tray)
    int card_y = dp(64);
    int card_h = dp(224);
    fill_round_rect(sx, card_y, sw, card_h, (float)dp(12), C_SURFACE, C_BORDER);

    int qr_box = dp(172);
    int qr_x = sx + (sw - qr_box) / 2;
    int qr_y = card_y + dp(14);
    fill_round_rect(qr_x, qr_y, qr_box, qr_box, (float)dp(8), 0xF4F5F7u, 0xF4F5F7u);
    if (g_app.qr_size > 0) {
        int quiet_pad = dp(10);
        int inner = qr_box - quiet_pad * 2;
        int mod_px = inner / g_app.qr_size;
        if (mod_px < 1) mod_px = 1;
        int real_sz = mod_px * g_app.qr_size;
        int ox = qr_x + (qr_box - real_sz) / 2;
        int oy = qr_y + (qr_box - real_sz) / 2;
        for (int r = 0; r < g_app.qr_size; r++) {
            for (int c = 0; c < g_app.qr_size; c++) {
                if (g_app.qr_mods[r * g_app.qr_size + c]) {
                    fill_rect(ox + c * mod_px, oy + r * mod_px, mod_px, mod_px, 0x0B0C0Eu);
                }
            }
        }
    } else {
        draw_text_utf8(lp->qr_loading, qr_x, qr_y, qr_box, qr_box, g_app.f_small, C_MUTED, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
    draw_text_utf8(lp->scan_hint, sx + dp(8), qr_y + qr_box + dp(10), sw - dp(16), dp(18),
        g_app.f_small, C_MUTED, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

    // Full-width Copy Access Code control with crisp 1.25px vector icon
    int copy_y = card_y + card_h + dp(12);
    {
        int hov = (g_app.hover_id == ACT_COPY_CODE);
        int prs = (g_app.press_id == ACT_COPY_CODE);
        uint32_t bg = prs ? C_SURFACE_PR : (hov ? C_SURFACE_HI : C_SURFACE);
        uint32_t bd = hov ? C_BORDER_HI : C_BORDER;
        fill_round_rect(sx, copy_y, sw, dp(36), (float)dp(9), bg, bd);
        int tw = measure_text_utf8(lp->copy_code, g_app.f_body);
        int total_w = dp(18) + tw;
        int ix = sx + (sw - total_w) / 2 + dp(6);
        draw_icon_copy((float)ix, (float)(copy_y + dp(18)), (float)dp(11), hov ? C_TEXT : C_SEC);
        draw_text_utf8(lp->copy_code, ix + dp(12), copy_y, tw + dp(6), dp(36), g_app.f_body, C_TEXT, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        add_hit(sx, copy_y, sw, dp(36), ACT_COPY_CODE);
        set_focus_rect(FOCUS_COPY_CODE, sx, copy_y, sw, dp(36));
    }

    // Structured tabular spec rows (strict 4px grid, aligned columns)
    int meta_y = copy_y + dp(48);
    fill_rect(sx, meta_y, sw, 1, C_BORDER);

    int r1_y = meta_y + dp(10);
    if (g_app.hover_id == ACT_COPY_ID) fill_round_rect(sx - dp(6), r1_y, sw + dp(12), dp(26), (float)dp(6), C_SURFACE, C_SURFACE);
    draw_text_utf8("ID", sx, r1_y, dp(48), dp(26), g_app.f_small, C_MUTED, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    draw_text_utf8(g_app.device_id[0] ? g_app.device_id : "--- --- ---", sx + dp(48), r1_y, sw - dp(48), dp(26),
        g_app.f_mono, (g_app.hover_id == ACT_COPY_ID) ? 0xFFFFFFu : C_TEXT, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    add_hit(sx, r1_y, sw, dp(26), ACT_COPY_ID);
    set_focus_rect(FOCUS_COPY_ID, sx, r1_y, sw, dp(26));

    int r2_y = r1_y + dp(30);
    char pin_fmt[24];
    if (strlen(g_app.pin) == 6) {
        snprintf(pin_fmt, sizeof(pin_fmt), "%.3s %.3s", g_app.pin, g_app.pin + 3);
    } else {
        snprintf(pin_fmt, sizeof(pin_fmt), "%s", g_app.pin[0] ? g_app.pin : "--- ---");
    }
    if (g_app.hover_id == ACT_COPY_PIN) fill_round_rect(sx - dp(6), r2_y, sw - dp(58), dp(26), (float)dp(6), C_SURFACE, C_SURFACE);
    draw_text_utf8("PIN", sx, r2_y, dp(48), dp(26), g_app.f_small, C_MUTED, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    draw_text_utf8(pin_fmt, sx + dp(48), r2_y, sw - dp(112), dp(26),
        g_app.f_mono, (g_app.hover_id == ACT_COPY_PIN) ? 0xFFFFFFu : C_TEXT, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    add_hit(sx, r2_y, sw - dp(60), dp(26), ACT_COPY_PIN);
    set_focus_rect(FOCUS_COPY_PIN, sx, r2_y, sw - dp(60), dp(26));
    draw_button(sx + sw - dp(54), r2_y + dp(1), dp(54), dp(24), lp->new_pin, ACT_REGEN_PIN, 0, g_app.f_small);
    set_focus_rect(FOCUS_REGEN_PIN, sx + sw - dp(54), r2_y + dp(1), dp(54), dp(24));

    // Tactile 2-segment [ 60 | 120 ] Hz stream control
    int r3_y = r2_y + dp(30);
    draw_text_utf8("FPS", sx, r3_y, dp(56), dp(26), g_app.f_small, C_MUTED, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    int seg_w = dp(104), seg_h = dp(24);
    int seg_x = sx + sw - seg_w;
    int seg_y = r3_y + dp(1);
    fill_round_rect(seg_x, seg_y, seg_w, seg_h, (float)dp(7), C_BG, C_BORDER);
    int is_120 = (g_app.target_fps >= 120);
    int h60 = (g_app.hover_id == ACT_FPS_60), h120 = (g_app.hover_id == ACT_FPS_120);
    if (!is_120) fill_round_rect(seg_x + dp(2), seg_y + dp(2), seg_w / 2 - dp(2), seg_h - dp(4), (float)dp(5), C_SURFACE_HI, C_BORDER_HI);
    else if (h60) fill_round_rect(seg_x + dp(2), seg_y + dp(2), seg_w / 2 - dp(2), seg_h - dp(4), (float)dp(5), C_SURFACE, C_SURFACE);
    if (is_120) fill_round_rect(seg_x + seg_w / 2, seg_y + dp(2), seg_w / 2 - dp(2), seg_h - dp(4), (float)dp(5), C_CRIMSON, C_CRIMSON);
    else if (h120) fill_round_rect(seg_x + seg_w / 2, seg_y + dp(2), seg_w / 2 - dp(2), seg_h - dp(4), (float)dp(5), C_SURFACE, C_SURFACE);
    draw_text_utf8("60", seg_x, seg_y, seg_w / 2, seg_h, g_app.f_small, !is_120 ? C_TEXT : C_MUTED, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    draw_text_utf8("120", seg_x + seg_w / 2, seg_y, seg_w / 2, seg_h, g_app.f_small, is_120 ? 0xFFFFFFu : C_MUTED, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    add_hit(seg_x, seg_y, seg_w / 2, seg_h, ACT_FPS_60);
    add_hit(seg_x + seg_w / 2, seg_y, seg_w / 2, seg_h, ACT_FPS_120);
    set_focus_rect(FOCUS_FPS_60, seg_x, seg_y, seg_w / 2, seg_h);
    set_focus_rect(FOCUS_FPS_120, seg_x + seg_w / 2, seg_y, seg_w / 2, seg_h);

    // Compact single-window capture selector (full screen vs any open occluded window)
    int r4_y = r3_y + dp(32);
    draw_text_utf8(lp->src_lbl, sx, r4_y, dp(64), dp(26), g_app.f_small, C_MUTED, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    int src_bw = sw - dp(68);
    int src_bx = sx + sw - src_bw;
    int src_by = r4_y + dp(1);
    int src_hov = (g_app.hover_id == ACT_PICK_SOURCE);
    fill_round_rect(src_bx, src_by, src_bw, dp(24), (float)dp(7), src_hov ? C_SURFACE_HI : C_SURFACE, src_hov ? C_BORDER_HI : C_BORDER);
    const char *src_txt = g_app.target_win_hwnd[0] ? g_app.target_win_label : lp->full_screen;
    draw_text_utf8(src_txt, src_bx + dp(8), src_by, src_bw - dp(24), dp(24), g_app.f_small,
        g_app.target_win_hwnd[0] ? C_TEXT : C_SEC, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    draw_text_utf8("\xE2\x96\xBE", src_bx + src_bw - dp(18), src_by, dp(14), dp(24), g_app.f_small, C_MUTED, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    add_hit(src_bx, src_by, src_bw, dp(24), ACT_PICK_SOURCE);
    set_focus_rect(FOCUS_PICK_SOURCE, src_bx, src_by, src_bw, dp(24));
    g_app.src_btn_rc.left = src_bx; g_app.src_btn_rc.top = src_by;
    g_app.src_btn_rc.right = src_bx + src_bw; g_app.src_btn_rc.bottom = src_by + dp(24);

    // Quiet darkroom footer anchored to sidebar bottom
    {
        char foot[64];
        snprintf(foot, sizeof(foot), "v%s \xC2\xB7 E2EE X25519%s",
            BD_CUR_VERSION, (!g_app.wan_ready && g_app.wan_connecting) ? " \xC2\xB7 4G..." : "");
        draw_text_utf8(foot, sx, H - dp(28), sw, dp(18), g_app.f_mono_sm, C_MUTED, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    }

    // ==================== RIGHT PANEL: CONNECT + ACCESS + RECENTS ====================
    int mx = sb_w + dp(28);
    int mw = W - mx - dp(28);

    // Header + optional 1-click crimson Update button + compact language switcher
    int hdr_right = dp(68);
    if (g_app.update_avail && g_app.update_tag[0]) {
        int uw = dp(132);
        char upd_lbl[48];
        if (g_app.update_busy) {
            snprintf(upd_lbl, sizeof(upd_lbl), "%s", lp->upd_busy);
        } else {
            snprintf(upd_lbl, sizeof(upd_lbl), lp->upd_btn, g_app.update_tag);
        }
        draw_button(mx + mw - dp(64) - uw, dp(22), uw, dp(28), upd_lbl, ACT_UPDATE, 1, g_app.f_small);
        set_focus_rect(FOCUS_UPDATE, mx + mw - dp(64) - uw, dp(22), uw, dp(28));
        hdr_right += uw + dp(8);
    }
    draw_text_utf8(lp->connect_title, mx, dp(22), mw - hdr_right, dp(28), g_app.f_h1, C_TEXT, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    char lang_lbl[16];
    snprintf(lang_lbl, sizeof(lang_lbl), "%s \xE2\x96\xBE", lp->code);
    draw_button(mx + mw - dp(56), dp(22), dp(56), dp(28), lang_lbl, ACT_CYCLE_LANG, 0, g_app.f_small);
    set_focus_rect(FOCUS_CYCLE_LANG, mx + mw - dp(56), dp(22), dp(56), dp(28));

    // Primary connect input (with live focus hairline!) + single crimson CTA
    int btn_w = dp(104);
    int inp_w = mw - btn_w - dp(12);
    fill_round_rect(mx, dp(64), inp_w, dp(40), (float)dp(8), C_SURFACE, (g_app.focus_id == FOCUS_EDIT_REMOTE) ? C_FOCUS : C_BORDER_HI);
    draw_button(mx + inp_w + dp(12), dp(64), btn_w, dp(40), lp->connect_btn, ACT_CONNECT, 1, g_app.f_body);
    set_focus_rect(FOCUS_CONNECT, mx + inp_w + dp(12), dp(64), btn_w, dp(40));

    // Secondary session utilities with subtle 1.25px vector icons
    int ql_y = dp(114);
    {
        int w1 = dp(138), w2 = dp(118);
        int h1 = (g_app.hover_id == ACT_OPEN_WEB), p1 = (g_app.press_id == ACT_OPEN_WEB);
        fill_round_rect(mx, ql_y, w1, dp(28), (float)dp(7), p1 ? C_SURFACE_PR : (h1 ? C_SURFACE_HI : C_SURFACE), h1 ? C_BORDER_HI : C_BORDER);
        draw_icon_globe((float)(mx + dp(15)), (float)(ql_y + dp(14)), (float)dp(10), h1 ? C_TEXT : C_SEC);
        draw_text_utf8(lp->open_web, mx + dp(26), ql_y, w1 - dp(32), dp(28), g_app.f_small, h1 ? C_TEXT : C_SEC, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        add_hit(mx, ql_y, w1, dp(28), ACT_OPEN_WEB);
        set_focus_rect(FOCUS_OPEN_WEB, mx, ql_y, w1, dp(28));

        int x2 = mx + w1 + dp(8);
        int h2 = (g_app.hover_id == ACT_COPY_URL), p2 = (g_app.press_id == ACT_COPY_URL);
        fill_round_rect(x2, ql_y, w2, dp(28), (float)dp(7), p2 ? C_SURFACE_PR : (h2 ? C_SURFACE_HI : C_SURFACE), h2 ? C_BORDER_HI : C_BORDER);
        draw_icon_link((float)(x2 + dp(15)), (float)(ql_y + dp(14)), (float)dp(10), h2 ? C_TEXT : C_SEC);
        draw_text_utf8(lp->copy_link, x2 + dp(26), ql_y, w2 - dp(32), dp(28), g_app.f_small, h2 ? C_TEXT : C_SEC, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        add_hit(x2, ql_y, w2, dp(28), ACT_COPY_URL);
        set_focus_rect(FOCUS_COPY_URL, x2, ql_y, w2, dp(28));

        if (has_ts) {
            int x3 = x2 + w2 + dp(8);
            int w3 = mw - (x3 - mx);
            if (w3 >= dp(90)) {
                char ts_btn[80];
                snprintf(ts_btn, sizeof(ts_btn), "Tailscale (%s)", g_app.ts_ip);
                draw_button(x3, ql_y, w3, dp(28), ts_btn, ACT_COPY_TS, 0, g_app.f_small);
                set_focus_rect(FOCUS_COPY_TS, x3, ql_y, w3, dp(28));
            }
        }
    }

    // Hairline divider -> Flat Unattended Access section
    fill_rect(mx, dp(156), mw, 1, C_BORDER);

    int uy = dp(170);
    draw_text_utf8(lp->unatt_title, mx, uy, mw - dp(104), dp(24), g_app.f_h2, C_TEXT, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    {
        const char *ust = g_app.has_unattended ? lp->unatt_active : lp->unatt_off;
        int utw = measure_text_utf8(ust, g_app.f_small);
        int utx = mx + mw - utw;
        fill_circle((float)(utx - dp(7)), (float)(uy + dp(12)), (float)dp(3), g_app.has_unattended ? C_EMERALD : C_MUTED);
        draw_text_utf8(ust, utx, uy, utw + dp(2), dp(24), g_app.f_small, g_app.has_unattended ? C_EMERALD : C_MUTED, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    }

    int py = dp(204);
    int right_btns = g_app.has_unattended ? dp(156) : dp(88);
    int pw = mw - right_btns - dp(12);
    fill_round_rect(mx, py, pw, dp(34), (float)dp(8), C_SURFACE, (g_app.focus_id == FOCUS_EDIT_PASS) ? C_FOCUS : C_BORDER_HI);
    if (g_app.has_unattended) {
        draw_button(mx + pw + dp(12), py, dp(84), dp(34), lp->save_btn, ACT_SAVE_PASS, 0, g_app.f_small);
        set_focus_rect(FOCUS_SAVE_PASS, mx + pw + dp(12), py, dp(84), dp(34));
        draw_button(mx + pw + dp(104), py, dp(52), dp(34), lp->clear_btn, ACT_CLEAR_PASS, 2, g_app.f_small);
        set_focus_rect(FOCUS_CLEAR_PASS, mx + pw + dp(104), py, dp(52), dp(34));
    } else {
        draw_button(mx + pw + dp(12), py, dp(88), dp(34), lp->save_btn, ACT_SAVE_PASS, 0, g_app.f_small);
        set_focus_rect(FOCUS_SAVE_PASS, mx + pw + dp(12), py, dp(88), dp(34));
    }

    // Real toggle-switch row for Start with Windows
    int ay = dp(246);
    int auto_hov = (g_app.hover_id == ACT_TOGGLE_AUTOSTART);
    if (auto_hov) fill_round_rect(mx - dp(8), ay, mw + dp(16), dp(30), (float)dp(8), C_SIDEBAR, C_SIDEBAR);
    draw_text_utf8(lp->autostart_lbl, mx, ay, mw - dp(48), dp(30), g_app.f_body, C_SEC, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    draw_toggle_switch(mx + mw - dp(36), ay + dp(5), g_app.autostart_on, ACT_TOGGLE_AUTOSTART);
    add_hit(mx, ay, mw, dp(30), ACT_TOGGLE_AUTOSTART);
    set_focus_rect(FOCUS_TOGGLE_AUTOSTART, mx, ay, mw, dp(30));

    // Compact 1-click Relay server row (optional; enables 9-digit Device ID connections)
    {
        int rly_y = dp(282);
        int lbl_w = dp(52), save_w = dp(76);
        int rx = mx + lbl_w;
        int rw = mw - lbl_w - save_w - dp(12);
        if (rw < dp(100)) rw = dp(100);
        draw_text_utf8(lp->relay_lbl, mx, rly_y, lbl_w - dp(4), dp(32), g_app.f_small, C_SEC, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        fill_round_rect(rx, rly_y, rw, dp(32), (float)dp(8), C_SURFACE, (g_app.focus_id == FOCUS_EDIT_RELAY) ? C_FOCUS : C_BORDER_HI);
        draw_button(rx + rw + dp(12), rly_y, save_w, dp(32), lp->save_btn, ACT_SAVE_RELAY, 0, g_app.f_small);
        set_focus_rect(FOCUS_SAVE_RELAY, rx + rw + dp(12), rly_y, save_w, dp(32));
    }

    // Hairline divider -> Recents section
    fill_rect(mx, dp(326), mw, 1, C_BORDER);

    int ry = dp(340);
    draw_text_utf8(lp->recents_title, mx, ry, mw - dp(48), dp(24), g_app.f_h2, C_TEXT, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    if (g_app.recent_count > 0) {
        char cnt_buf[16];
        snprintf(cnt_buf, sizeof(cnt_buf), "%d", g_app.recent_count);
        draw_text_utf8(cnt_buf, mx + mw - dp(48), ry, dp(48), dp(24), g_app.f_mono_sm, C_MUTED, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    }

    int cy = dp(372);
    g_app.recents_rc.left = mx;
    g_app.recents_rc.top = dp(334);
    g_app.recents_rc.right = mx + mw;
    g_app.recents_rc.bottom = H - dp(12);
    if (g_app.recent_count == 0) {
        g_app.recent_visible = 0;
        g_app.recent_scroll = 0;
        int well_h = H - cy - dp(24);
        if (well_h > dp(116)) well_h = dp(116);
        if (well_h < dp(68)) well_h = dp(68);
        fill_round_rect(mx, cy, mw, well_h, (float)dp(10), C_SIDEBAR, C_BORDER);
        draw_icon_clock((float)(mx + mw / 2), (float)(cy + well_h / 2 - dp(12)), (float)dp(9), C_MUTED);
        draw_text_utf8(lp->recents_empty, mx + dp(16), cy + well_h / 2 + dp(4), mw - dp(32), dp(22),
            g_app.f_small, C_MUTED, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    } else {
        int row_h = dp(44), row_step = dp(50);
        int vis = (H - dp(20) - cy) / row_step;
        if (vis < 1) vis = 1;
        g_app.recent_visible = vis;
        int max_scroll = g_app.recent_count - vis;
        if (max_scroll < 0) max_scroll = 0;
        if (g_app.recent_scroll > max_scroll) g_app.recent_scroll = max_scroll;
        if (g_app.recent_scroll < 0) g_app.recent_scroll = 0;

        int need_sb = (g_app.recent_count > vis);
        int rw = need_sb ? (mw - dp(10)) : mw;
        int cy0 = cy;
        for (int s = 0; s < vis && (g_app.recent_scroll + s) < g_app.recent_count; s++) {
            int i = g_app.recent_scroll + s;
            int editing = (g_app.edit_recent_idx == i);
            int row_hov = (g_app.hover_id == (ActionId)(ACT_RECENT_BASE + i)
                        || g_app.hover_id == (ActionId)(ACT_RECENT_EDIT_BASE + i)
                        || g_app.hover_id == (ActionId)(ACT_RECENT_DEL_BASE + i));
            uint32_t row_bd = editing ? C_FOCUS : (row_hov ? C_BORDER_HI : C_BORDER);
            fill_round_rect(mx, cy, rw, row_h, (float)dp(8), (editing || row_hov) ? C_SURFACE : C_SIDEBAR, row_bd);
            set_focus_rect((FocusId)(FOCUS_RECENT_CONNECT_BASE + i), mx, cy, rw, row_h);

            int text_w = rw - dp(168);
            if (text_w < dp(60)) text_w = dp(60);
            if (!editing) {
                const char *lbl = g_app.recents[i].label;
                const char *cd = g_app.recents[i].code;
                if (lbl[0] && strcmp(lbl, cd) != 0) {
                    draw_text_utf8(lbl, mx + dp(12), cy + dp(4), text_w, dp(19), g_app.f_body, C_TEXT, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                    draw_text_utf8(cd, mx + dp(12), cy + dp(22), text_w, dp(17), g_app.f_mono_sm, C_MUTED, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                } else {
                    draw_text_utf8(cd, mx + dp(12), cy, text_w, row_h, g_app.f_mono_sm, C_TEXT, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                }
                add_hit(mx, cy, rw - dp(72), row_h, (ActionId)(ACT_RECENT_BASE + i));
            }

            draw_button(mx + rw - dp(148), cy + dp(8), dp(76), dp(28), lp->connect_btn, (ActionId)(ACT_RECENT_BASE + i), row_hov && !editing ? 1 : 0, g_app.f_small);

            int ex = mx + rw - dp(66), ey = cy + dp(8);
            int ehov = (g_app.hover_id == (ActionId)(ACT_RECENT_EDIT_BASE + i));
            int eprs = (g_app.press_id == (ActionId)(ACT_RECENT_EDIT_BASE + i));
            fill_round_rect(ex, ey, dp(28), dp(28), (float)dp(8),
                editing ? C_SURFACE_HI : (eprs ? C_SURFACE_HI : (ehov ? C_SURFACE : C_SIDEBAR)),
                (editing || ehov) ? C_BORDER_HI : (row_hov ? C_SURFACE : C_SIDEBAR));
            draw_icon_edit((float)(ex + dp(14)), (float)(ey + dp(14)), (float)dp(11), (editing || ehov) ? C_TEXT : C_SEC);
            add_hit(ex, ey, dp(28), dp(28), (ActionId)(ACT_RECENT_EDIT_BASE + i));
            set_focus_rect((FocusId)(FOCUS_RECENT_EDIT_BASE + i), ex, ey, dp(28), dp(28));

            draw_button(mx + rw - dp(34), cy + dp(8), dp(28), dp(28), "\xC3\x97", (ActionId)(ACT_RECENT_DEL_BASE + i), 2, g_app.f_body);
            set_focus_rect((FocusId)(FOCUS_RECENT_DEL_BASE + i), mx + rw - dp(34), cy + dp(8), dp(28), dp(28));
            cy += row_step;
        }
        if (need_sb) {
            int track_h = vis * row_step - (row_step - row_h);
            int tx = mx + mw - dp(4);
            fill_round_rect(tx, cy0, dp(4), track_h, (float)dp(2), C_SIDEBAR, C_SIDEBAR);
            int thumb_h = (track_h * vis) / g_app.recent_count;
            if (thumb_h < dp(24)) thumb_h = dp(24);
            int thumb_y = cy0 + ((track_h - thumb_h) * g_app.recent_scroll) / max_scroll;
            fill_round_rect(tx, thumb_y, dp(4), thumb_h, (float)dp(2), C_BORDER_HI, C_BORDER_HI);
        }
    }

    if (g_app.toast_msg[0]) {
        int tw = measure_text_utf8(g_app.toast_msg, g_app.f_small) + dp(34);
        if (tw < dp(156)) tw = dp(156);
        if (tw > mw) tw = mw;
        int th = dp(30);
        int ty = H - dp(44);
        fill_round_rect(mx + mw - tw, ty, tw, th, (float)dp(8), C_SURFACE_HI, C_BORDER_HI);
        fill_circle((float)(mx + mw - tw + dp(12)), (float)(ty + th / 2), (float)dp(3), C_EMERALD);
        draw_text_utf8(g_app.toast_msg, mx + mw - tw + dp(22), ty, tw - dp(30), th, g_app.f_small, C_TEXT, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    }

    if (g_app.focus_id != FOCUS_NONE) {
        RECT *fr = &g_app.focus_rc[g_app.focus_id];
        if (fr->right > fr->left && fr->bottom > fr->top) {
            int pad = dp(2);
            stroke_round_rect(fr->left - pad, fr->top - pad, fr->right - fr->left + pad * 2,
                fr->bottom - fr->top + pad * 2, (float)dp(9) + (float)pad, C_FOCUS, 1.6f);
        }
    }

    BitBlt(hdc, 0, 0, W, H, g_app.mem_dc, 0, 0, SRCCOPY);
}

static ActionId hit_test(int x, int y) {
    for (int i = g_app.hit_count - 1; i >= 0; i--) {
        RECT *r = &g_app.hits[i].rc;
        if (x >= r->left && x <= r->right && y >= r->top && y <= r->bottom) return g_app.hits[i].id;
    }
    return ACT_NONE;
}

static FocusId focus_for_edit_cid(int cid) {
    if (cid == ID_EDIT_REMOTE) return FOCUS_EDIT_REMOTE;
    if (cid == ID_EDIT_PASS) return FOCUS_EDIT_PASS;
    if (cid == ID_EDIT_RELAY) return FOCUS_EDIT_RELAY;
    if (cid == ID_EDIT_RENAME) return FOCUS_EDIT_RENAME;
    return FOCUS_NONE;
}

static int focus_is_edit(FocusId id) {
    return id >= FOCUS_EDIT_REMOTE && id <= FOCUS_EDIT_RENAME;
}

static HWND focus_edit_hwnd(FocusId id) {
    if (id == FOCUS_EDIT_REMOTE) return g_app.edit_remote;
    if (id == FOCUS_EDIT_PASS) return g_app.edit_pass;
    if (id == FOCUS_EDIT_RELAY) return g_app.edit_relay;
    if (id == FOCUS_EDIT_RENAME) return g_app.edit_rename;
    return NULL;
}

static int focus_recent_kind(FocusId id, int *idx) {
    if (id >= FOCUS_RECENT_CONNECT_BASE && id < FOCUS_RECENT_EDIT_BASE) {
        *idx = (int)(id - FOCUS_RECENT_CONNECT_BASE);
        return 0;
    }
    if (id >= FOCUS_RECENT_EDIT_BASE && id < FOCUS_RECENT_DEL_BASE) {
        *idx = (int)(id - FOCUS_RECENT_EDIT_BASE);
        return 1;
    }
    if (id >= FOCUS_RECENT_DEL_BASE && id < FOCUS_COUNT) {
        *idx = (int)(id - FOCUS_RECENT_DEL_BASE);
        return 2;
    }
    return -1;
}

static FocusId focus_recent_id(int kind, int idx) {
    if (kind == 0) return (FocusId)(FOCUS_RECENT_CONNECT_BASE + idx);
    if (kind == 1) return (FocusId)(FOCUS_RECENT_EDIT_BASE + idx);
    return (FocusId)(FOCUS_RECENT_DEL_BASE + idx);
}

static ActionId focus_action(FocusId id) {
    int ridx = 0;
    int rkind = focus_recent_kind(id, &ridx);
    if (rkind == 0) return (ActionId)(ACT_RECENT_BASE + ridx);
    if (rkind == 1) return (ActionId)(ACT_RECENT_EDIT_BASE + ridx);
    if (rkind == 2) return (ActionId)(ACT_RECENT_DEL_BASE + ridx);
    switch (id) {
        case FOCUS_COPY_CODE: return ACT_COPY_CODE;
        case FOCUS_COPY_ID: return ACT_COPY_ID;
        case FOCUS_COPY_PIN: return ACT_COPY_PIN;
        case FOCUS_REGEN_PIN: return ACT_REGEN_PIN;
        case FOCUS_FPS_60: return ACT_FPS_60;
        case FOCUS_FPS_120: return ACT_FPS_120;
        case FOCUS_PICK_SOURCE: return ACT_PICK_SOURCE;
        case FOCUS_COPY_TS: return ACT_COPY_TS;
        case FOCUS_OPEN_WEB: return ACT_OPEN_WEB;
        case FOCUS_COPY_URL: return ACT_COPY_URL;
        case FOCUS_UPDATE: return ACT_UPDATE;
        case FOCUS_CYCLE_LANG: return ACT_CYCLE_LANG;
        case FOCUS_CONNECT: return ACT_CONNECT;
        case FOCUS_SAVE_PASS: return ACT_SAVE_PASS;
        case FOCUS_CLEAR_PASS: return ACT_CLEAR_PASS;
        case FOCUS_TOGGLE_AUTOSTART: return ACT_TOGGLE_AUTOSTART;
        case FOCUS_SAVE_RELAY: return ACT_SAVE_RELAY;
        default: return ACT_NONE;
    }
}

static int focus_visible(FocusId id) {
    if (id == FOCUS_NONE) return 0;
    int ridx = 0;
    if (focus_recent_kind(id, &ridx) >= 0) return ridx < g_app.recent_count;
    if (id == FOCUS_EDIT_REMOTE) return g_app.edit_remote && IsWindowVisible(g_app.edit_remote);
    if (id == FOCUS_EDIT_PASS) return g_app.edit_pass && IsWindowVisible(g_app.edit_pass);
    if (id == FOCUS_EDIT_RELAY) return g_app.edit_relay && IsWindowVisible(g_app.edit_relay);
    if (id == FOCUS_EDIT_RENAME) {
        return g_app.edit_recent_idx >= 0 && g_app.edit_rename && IsWindowVisible(g_app.edit_rename);
    }
    if (id == FOCUS_UPDATE) return g_app.update_avail && g_app.update_tag[0] && !g_app.update_busy;
    if (id == FOCUS_CLEAR_PASS) return g_app.has_unattended != 0;
    if (id == FOCUS_COPY_TS) {
        if (!g_app.ts_ip[0]) return 0;
        RECT cr;
        GetClientRect(g_app.hwnd, &cr);
        int mx = dp(312) + dp(28);
        int mw = cr.right - mx - dp(28);
        return mw - dp(272) >= dp(90);
    }
    return 1;
}

static const FocusId k_focus_order[] = {
    FOCUS_EDIT_REMOTE,
    FOCUS_CONNECT,
    FOCUS_CYCLE_LANG,
    FOCUS_UPDATE,
    FOCUS_OPEN_WEB,
    FOCUS_COPY_URL,
    FOCUS_COPY_TS,
    FOCUS_FPS_60,
    FOCUS_FPS_120,
    FOCUS_PICK_SOURCE,
    FOCUS_EDIT_PASS,
    FOCUS_SAVE_PASS,
    FOCUS_CLEAR_PASS,
    FOCUS_TOGGLE_AUTOSTART,
    FOCUS_EDIT_RELAY,
    FOCUS_SAVE_RELAY,
    FOCUS_EDIT_RENAME,
    FOCUS_COPY_CODE,
    FOCUS_COPY_ID,
    FOCUS_COPY_PIN,
    FOCUS_REGEN_PIN
};

static FocusId focus_step(FocusId cur, int dir) {
    FocusId order[FOCUS_COUNT];
    int n = 0;
    int fixed_n = (int)(sizeof(k_focus_order) / sizeof(k_focus_order[0]));
    int recent_n = g_app.recent_count;
    if (recent_n > MAX_RECENTS) recent_n = MAX_RECENTS;
    for (int i = 0; i < fixed_n; i++) {
        if (k_focus_order[i] == FOCUS_COPY_CODE) {
            for (int j = 0; j < recent_n; j++) {
                order[n++] = (FocusId)(FOCUS_RECENT_CONNECT_BASE + j);
                order[n++] = (FocusId)(FOCUS_RECENT_EDIT_BASE + j);
                order[n++] = (FocusId)(FOCUS_RECENT_DEL_BASE + j);
            }
        }
        order[n++] = k_focus_order[i];
    }
    int idx = -1;
    if (cur != FOCUS_NONE) {
        for (int i = 0; i < n; i++) {
            if (order[i] == cur) { idx = i; break; }
        }
    }
    if (idx < 0) idx = dir > 0 ? -1 : n;
    for (int k = 0; k < n; k++) {
        idx = (idx + dir + n) % n;
        if (focus_visible(order[idx])) return order[idx];
    }
    return FOCUS_NONE;
}

static void focus_set(FocusId id) {
    int ridx = 0;
    if (focus_recent_kind(id, &ridx) >= 0) {
        int vis = g_app.recent_visible > 0 ? g_app.recent_visible : 1;
        if (ridx < g_app.recent_scroll) g_app.recent_scroll = ridx;
        else if (ridx >= g_app.recent_scroll + vis) g_app.recent_scroll = ridx - vis + 1;
        if (g_app.recent_scroll < 0) g_app.recent_scroll = 0;
    }
    g_app.focus_id = id;
    if (focus_is_edit(id)) {
        HWND h = focus_edit_hwnd(id);
        if (h && GetFocus() != h) SetFocus(h);
    } else if (g_app.hwnd && GetFocus() != g_app.hwnd) {
        SetFocus(g_app.hwnd);
    }
    if (g_app.hwnd) InvalidateRect(g_app.hwnd, NULL, FALSE);
}

static void focus_clear(void) {
    int changed = g_app.focus_id != FOCUS_NONE || (g_app.hwnd && GetFocus() != g_app.hwnd);
    g_app.focus_id = FOCUS_NONE;
    if (g_app.hwnd && GetFocus() != g_app.hwnd) SetFocus(g_app.hwnd);
    if (changed && g_app.hwnd) InvalidateRect(g_app.hwnd, NULL, FALSE);
}

static FocusId focus_hit_at(int x, int y, ActionId h) {
    if (h == ACT_NONE) return FOCUS_NONE;
    for (int i = 1; i < FOCUS_COUNT; i++) {
        FocusId id = (FocusId)i;
        if (focus_is_edit(id) || !focus_visible(id) || focus_action(id) != h) continue;
        RECT *r = &g_app.focus_rc[id];
        if (x >= r->left && x <= r->right && y >= r->top && y <= r->bottom) return id;
    }
    return FOCUS_NONE;
}

static void focus_revalidate(void) {
    FocusId id = g_app.focus_id;
    if (id == FOCUS_NONE || focus_is_edit(id) || focus_visible(id)) return;
    int ridx = 0;
    int rkind = focus_recent_kind(id, &ridx);
    if (rkind >= 0) {
        if (g_app.recent_count > 0) {
            if (ridx >= g_app.recent_count) ridx = g_app.recent_count - 1;
            focus_set(focus_recent_id(rkind, ridx));
        } else {
            focus_set(FOCUS_COPY_CODE);
        }
        return;
    }
    focus_set(focus_step(id, 1));
}

static void pick_capture_source_menu(void) {
    const LangPack *lp = L();
    HMENU menu = CreatePopupMenu();
    if (!menu) return;

    wchar_t wfull[64] = {0};
    MultiByteToWideChar(CP_UTF8, 0, lp->full_screen, -1, wfull, 64);
    AppendMenuW(menu, MF_STRING | (g_app.target_win_hwnd[0] ? 0 : MF_CHECKED), 1, wfull);

    uint8_t list_buf[16384];
    char hwnds[32][32];
    char labels[32][64];
    int count = 0;
    int32_t n = bd_win_list_windows(list_buf, sizeof(list_buf));
    if (n > 0) {
        list_buf[(size_t)n < sizeof(list_buf) ? (size_t)n : sizeof(list_buf) - 1] = 0;
        AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
        char *line = (char *)list_buf;
        while (*line && count < 32) {
            char *nl = strchr(line, '\n');
            if (nl) *nl = '\0';
            char *t1 = strchr(line, '\t');
            char *t2 = t1 ? strchr(t1 + 1, '\t') : NULL;
            char *t3 = t2 ? strchr(t2 + 1, '\t') : NULL;
            if (t1 && t2 && t3) {
                *t1 = '\0'; *t2 = '\0'; *t3 = '\0';
                const char *hw = line, *st = t2 + 1, *title = t3 + 1;
                snprintf(hwnds[count], sizeof(hwnds[count]), "%s", hw);
                sanitize_label(labels[count], sizeof(labels[count]), title);
                char item_utf8[128];
                snprintf(item_utf8, sizeof(item_utf8), "%s%s", labels[count],
                    strcmp(st, "min") == 0 ? " (min)" : "");
                wchar_t witem[128] = {0};
                MultiByteToWideChar(CP_UTF8, 0, item_utf8, -1, witem, 128);
                UINT fl = MF_STRING | (strcmp(g_app.target_win_hwnd, hw) == 0 ? MF_CHECKED : 0);
                AppendMenuW(menu, fl, (UINT_PTR)(2 + count), witem);
                count++;
            }
            if (!nl) break;
            line = nl + 1;
        }
    }

    POINT pt = { g_app.src_btn_rc.left, g_app.src_btn_rc.bottom };
    ClientToScreen(g_app.hwnd, &pt);
    UINT cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RIGHTBUTTON,
        pt.x, pt.y, 0, g_app.hwnd, NULL);
    DestroyMenu(menu);

    if (cmd == 1) {
        if (g_app.target_win_hwnd[0]) {
            g_app.target_win_hwnd[0] = '\0';
            g_app.target_win_label[0] = '\0';
            start_host_process();
            show_toast(lp->full_screen);
        }
    } else if (cmd >= 2 && (int)(cmd - 2) < count) {
        int idx = (int)(cmd - 2);
        snprintf(g_app.target_win_hwnd, sizeof(g_app.target_win_hwnd), "%s", hwnds[idx]);
        snprintf(g_app.target_win_label, sizeof(g_app.target_win_label), "%s", labels[idx]);
        start_host_process();
        show_toast(g_app.target_win_label);
    }
    if (g_app.focus_id == FOCUS_PICK_SOURCE) focus_set(FOCUS_PICK_SOURCE);
}

static void on_action(ActionId id) {
    const LangPack *lp = L();
    if (id == ACT_COPY_CODE && g_app.pair_code[0]) {
        copy_to_clipboard(g_app.pair_code);
        show_toast(lp->t_code_copied);
    } else if (id == ACT_COPY_ID && g_app.device_id[0]) {
        copy_to_clipboard(g_app.device_id);
        show_toast(lp->t_id_copied);
    } else if (id == ACT_COPY_PIN && g_app.pin[0]) {
        copy_to_clipboard(g_app.pin);
        show_toast(lp->t_code_copied);
    } else if (id == ACT_REGEN_PIN) {
        gen_random_pin(g_app.pin);
        start_host_process();
        show_toast(lp->t_pin_updated);
    } else if (id == ACT_FPS_60 || id == ACT_FPS_120) {
        int want_fps = (id == ACT_FPS_120) ? 120 : 60;
        if (g_app.target_fps != want_fps) {
            g_app.target_fps = want_fps;
            save_config();
            start_host_process();
            char msg[64];
            snprintf(msg, sizeof(msg), lp->t_fps_set, g_app.target_fps);
            show_toast(msg);
        }
    } else if (id == ACT_PICK_SOURCE) {
        pick_capture_source_menu();
    } else if (id == ACT_CYCLE_LANG) {
        g_app.lang = (g_app.lang + 1) % LANG_COUNT;
        save_config();
        InvalidateRect(g_app.edit_remote, NULL, TRUE);
        InvalidateRect(g_app.edit_pass, NULL, TRUE);
        if (g_app.edit_relay) InvalidateRect(g_app.edit_relay, NULL, TRUE);
    } else if (id == ACT_CONNECT) {
        wchar_t wbuf[256] = {0};
        char buf[512] = {0};
        GetWindowTextW(g_app.edit_remote, wbuf, 256);
        WideCharToMultiByte(CP_UTF8, 0, wbuf, -1, buf, sizeof(buf), NULL, NULL);
        open_remote_target(buf);
    } else if (id == ACT_SAVE_RELAY) {
        wchar_t wbuf[192] = {0};
        char utf8[384] = {0}, clean[192] = {0};
        GetWindowTextW(g_app.edit_relay, wbuf, 192);
        WideCharToMultiByte(CP_UTF8, 0, wbuf, -1, utf8, sizeof(utf8), NULL, NULL);
        sanitize_cli_arg(clean, sizeof(clean), utf8);
        snprintf(g_app.relay, sizeof(g_app.relay), "%s", clean);
        save_config();
        start_host_process();
        show_toast(g_app.relay[0] ? lp->t_relay_saved : lp->t_relay_cleared);
    } else if (id == ACT_SAVE_PASS) {
        wchar_t wbuf[128] = {0};
        GetWindowTextW(g_app.edit_pass, wbuf, 128);
        char utf8[256] = {0};
        WideCharToMultiByte(CP_UTF8, 0, wbuf, -1, utf8, sizeof(utf8), NULL, NULL);
        if (strlen(utf8) < 4) {
            show_toast(lp->t_pass_short);
        } else {
            make_salted_pass_hash(utf8, g_app.pass_hash);
            g_app.has_unattended = 1;
            save_config();
            SetWindowTextW(g_app.edit_pass, L"");
            layout_edit_controls();
            start_host_process();
            show_toast(lp->t_pass_saved);
        }
        SecureZeroMemory(wbuf, sizeof(wbuf));
        SecureZeroMemory(utf8, sizeof(utf8));
    } else if (id == ACT_CLEAR_PASS) {
        g_app.has_unattended = 0;
        g_app.pass_hash[0] = '\0';
        save_config();
        layout_edit_controls();
        start_host_process();
        show_toast(lp->t_pass_cleared);
    } else if (id == ACT_TOGGLE_AUTOSTART) {
        int want = !g_app.autostart_on;
        if (set_autostart_registry(want)) {
            g_app.autostart_on = want;
            show_toast(want ? lp->t_auto_on : lp->t_auto_off);
        }
    } else if (id == ACT_COPY_TS && g_app.ts_code[0]) {
        copy_to_clipboard(g_app.ts_code);
        show_toast(lp->t_ts_copied);
    } else if (id == ACT_OPEN_WEB && g_app.web_url[0]) {
        ShellExecuteA(NULL, "open", g_app.web_url, NULL, NULL, SW_SHOWNORMAL);
    } else if (id == ACT_COPY_URL && g_app.web_url[0]) {
        copy_to_clipboard(g_app.web_url);
        show_toast(lp->t_link_copied);
    } else if (id == ACT_UPDATE && g_app.update_avail && !g_app.update_busy) {
        g_app.update_busy = 1;
        show_toast(lp->upd_busy);
        HANDLE th = CreateThread(NULL, 0, apply_update_thread, (LPVOID)g_app.hwnd, 0, NULL);
        if (th) CloseHandle(th);
        else g_app.update_busy = 0;
    } else if (id >= ACT_RECENT_BASE && id < ACT_RECENT_BASE + MAX_RECENTS) {
        int idx = (int)(id - ACT_RECENT_BASE);
        if (idx < g_app.recent_count) open_remote_target(g_app.recents[idx].code);
    } else if (id >= ACT_RECENT_DEL_BASE && id < ACT_RECENT_DEL_BASE + MAX_RECENTS) {
        int idx = (int)(id - ACT_RECENT_DEL_BASE);
        if (g_app.edit_recent_idx >= 0) finish_rename_recent(0);
        if (idx < g_app.recent_count) {
            memmove(&g_app.recents[idx], &g_app.recents[idx + 1], (size_t)(g_app.recent_count - idx - 1) * sizeof(RecentItem));
            g_app.recent_count--;
            if (g_app.recent_scroll > 0 && g_app.recent_scroll >= g_app.recent_count) g_app.recent_scroll = g_app.recent_count - 1;
            if (g_app.recent_scroll < 0) g_app.recent_scroll = 0;
            save_recents();
        }
    } else if (id >= ACT_RECENT_EDIT_BASE && id < ACT_RECENT_EDIT_BASE + MAX_RECENTS) {
        int idx = (int)(id - ACT_RECENT_EDIT_BASE);
        if (g_app.edit_recent_idx == idx) finish_rename_recent(1);
        else if (!(g_app.rename_closed_idx == idx && (GetTickCount() - g_app.rename_closed_tick) < 250u)) {
            begin_rename_recent(idx);
        }
        g_app.rename_closed_idx = -1;
    }
    focus_revalidate();
    InvalidateRect(g_app.hwnd, NULL, FALSE);
}

static LRESULT CALLBACK gui_wndproc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            paint_app(hdc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_SIZE:
            if (wp == SIZE_MINIMIZED) {
                SetProcessWorkingSetSize(GetCurrentProcess(), (SIZE_T)-1, (SIZE_T)-1);
                return 0;
            }
            layout_edit_controls();
            focus_revalidate();
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        case WM_GETMINMAXINFO: {
            MINMAXINFO *mm = (MINMAXINFO *)lp;
            mm->ptMinTrackSize.x = dp(760);
            mm->ptMinTrackSize.y = dp(506);
            return 0;
        }
        case WM_CTLCOLOREDIT: {
            HDC edc = (HDC)wp;
            SetTextColor(edc, rgb_to_cref(C_TEXT));
            SetBkColor(edc, rgb_to_cref(C_SURFACE));
            return (LRESULT)g_app.edit_brush;
        }
        case WM_COMMAND: {
            int cid = LOWORD(wp), code = HIWORD(wp);
            if ((cid == ID_EDIT_REMOTE || cid == ID_EDIT_PASS || cid == ID_EDIT_RENAME || cid == ID_EDIT_RELAY) &&
                code == EN_CHANGE) {
                InvalidateRect((HWND)lp, NULL, TRUE);
                return 0;
            }
            if ((cid == ID_EDIT_REMOTE || cid == ID_EDIT_PASS || cid == ID_EDIT_RENAME || cid == ID_EDIT_RELAY) &&
                (code == EN_SETFOCUS || code == EN_KILLFOCUS)) {
                FocusId eid = focus_for_edit_cid(cid);
                if (code == EN_SETFOCUS) {
                    g_app.focus_id = eid;
                } else {
                    if (cid == ID_EDIT_RENAME && g_app.edit_recent_idx >= 0) {
                        g_app.rename_closed_idx = g_app.edit_recent_idx;
                        g_app.rename_closed_tick = GetTickCount();
                        finish_rename_recent(1);
                    }
                    if (g_app.focus_id == eid) g_app.focus_id = FOCUS_NONE;
                }
                InvalidateRect(hwnd, NULL, FALSE);
            }
            return 0;
        }
        case WM_MOUSEWHEEL: {
            if (g_app.recent_count > g_app.recent_visible && g_app.recent_visible > 0) {
                POINT pt = { (short)LOWORD(lp), (short)HIWORD(lp) };
                ScreenToClient(hwnd, &pt);
                if (PtInRect(&g_app.recents_rc, pt)) {
                    if (g_app.edit_recent_idx >= 0) finish_rename_recent(1);
                    int delta = GET_WHEEL_DELTA_WPARAM(wp);
                    int max_scroll = g_app.recent_count - g_app.recent_visible;
                    if (max_scroll < 0) max_scroll = 0;
                    g_app.recent_scroll += (delta > 0) ? -1 : 1;
                    if (g_app.recent_scroll < 0) g_app.recent_scroll = 0;
                    if (g_app.recent_scroll > max_scroll) g_app.recent_scroll = max_scroll;
                    InvalidateRect(hwnd, NULL, FALSE);
                    return 0;
                }
            }
            return 0;
        }
        case WM_MOUSEMOVE: {
            if (!g_app.tracking_mouse) {
                TRACKMOUSEEVENT tme = { sizeof(tme), TME_LEAVE, hwnd, 0 };
                if (TrackMouseEvent(&tme)) g_app.tracking_mouse = 1;
            }
            ActionId h = hit_test((short)LOWORD(lp), (short)HIWORD(lp));
            if (h != g_app.hover_id) {
                g_app.hover_id = h;
                InvalidateRect(hwnd, NULL, FALSE);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            g_app.tracking_mouse = 0;
            if (g_app.hover_id != ACT_NONE) {
                g_app.hover_id = ACT_NONE;
                InvalidateRect(hwnd, NULL, FALSE);
            }
            return 0;
        case WM_SETCURSOR:
            if (LOWORD(lp) == HTCLIENT && g_app.hover_id != ACT_NONE) {
                SetCursor(LoadCursorA(NULL, IDC_HAND));
                return TRUE;
            }
            break;
        case WM_LBUTTONDOWN: {
            int x = (short)LOWORD(lp), y = (short)HIWORD(lp);
            ActionId h = hit_test(x, y);
            FocusId fid = focus_hit_at(x, y, h);
            if (fid != FOCUS_NONE) focus_set(fid);
            else focus_clear();
            g_app.press_id = h;
            if (h != ACT_NONE) InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        }
        case WM_LBUTTONUP: {
            ActionId h = hit_test((short)LOWORD(lp), (short)HIWORD(lp));
            ActionId p = g_app.press_id;
            g_app.press_id = ACT_NONE;
            if (h != ACT_NONE && h == p) on_action(h);
            else InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        }
        case WM_TIMER:
            if (wp == ID_TIMER_POLL) poll_pipes();
            return 0;
        case WM_CF_READY:
            launch_cloudflared_now();
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        case WM_WAN_LIVE:
            if (lp != (LPARAM)InterlockedCompareExchange(&g_app.wan_gen, 0, 0)) return 0;
            g_app.wan_connecting = 0;
            if (wp == 1) {
                g_app.wan_ready = 1;
                g_app.wan_retries = 0;
                // Never disconnect an active viewer who already scanned the instant Wi-Fi QR!
                if (g_app.viewer_connected) {
                    g_app.wan_restart_pending = 1;
                } else {
                    start_host_process();
                    show_toast(L()->st_online);
                }
            } else {
                // Quick Tunnel subdomain failed to publish DNS in 35s -> backoff & auto-heal with a fresh tunnel!
                g_app.wan_ready = 0;
                g_app.wan_registered = 0;
                if (g_app.wan_retries < 3) {
                    DWORD delay = 2000u << g_app.wan_retries;
                    g_app.wan_retries++;
                    g_app.cf_next_launch_tick = GetTickCount() + delay;
                }
            }
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        case WM_UPD_STOP_CHILDREN:
            stop_child(&g_app.host_pi, &g_app.host_stdout_r);
            stop_child(&g_app.cf_pi, &g_app.cf_stderr_r);
            stop_child(&g_app.relay_pi, NULL);
            if (g_app.upd_stop_evt) SetEvent(g_app.upd_stop_evt);
            return 0;
        case WM_UPD_READY:
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        case WM_UPD_DONE:
            g_app.update_busy = 0;
            if (wp == 1) {
                DestroyWindow(hwnd);
            } else {
                char rel_url[160];
                snprintf(rel_url, sizeof(rel_url), "https://github.com/%s/releases/tag/%s", BD_REPO_SLUG, g_app.update_tag);
                show_toast(L()->t_upd_fail);
                ShellExecuteA(NULL, "open", rel_url, NULL, NULL, SW_SHOWNORMAL);
                InvalidateRect(hwnd, NULL, FALSE);
            }
            return 0;
        case WM_DESTROY:
            KillTimer(hwnd, ID_TIMER_POLL);
            stop_child(&g_app.host_pi, &g_app.host_stdout_r);
            stop_child(&g_app.cf_pi, &g_app.cf_stderr_r);
            stop_child(&g_app.relay_pi, NULL);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static HFONT make_font(const wchar_t *face, int px, int weight) {
    return CreateFontW(-dp(px), 0, 0, 0, weight, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, face);
}

int32_t bd_gui_run(int32_t auto_wan) {
    (void)auto_wan;
    DWORD pids[2];
    if (GetConsoleProcessList(pids, 2) == 1) FreeConsole();
    SetProcessDPIAware();
    memset(&g_app, 0, sizeof(g_app));
    g_app.edit_recent_idx = -1;
    g_app.rename_closed_idx = -1;
    g_app.upd_stop_evt = CreateEventW(NULL, TRUE, FALSE, NULL);

    HDC sdc = GetDC(NULL);
    g_app.dpi = sdc ? ((float)GetDeviceCaps(sdc, LOGPIXELSX) / 96.0f) : 1.0f;
    if (sdc) ReleaseDC(NULL, sdc);
    if (g_app.dpi < 1.0f) g_app.dpi = 1.0f;

    load_config();
    g_app.port = find_free_port(21118);
    gen_random_pin(g_app.pin);
    load_recents();

    g_app.f_serif   = make_font(L"Georgia", 21, FW_NORMAL);
    g_app.f_serif_it = CreateFontW(-dp(21), 0, 0, 0, FW_NORMAL, TRUE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Georgia");
    g_app.f_h1      = make_font(L"Segoe UI", 18, FW_SEMIBOLD);
    g_app.f_h2      = make_font(L"Segoe UI", 13, FW_SEMIBOLD);
    g_app.f_body    = make_font(L"Segoe UI", 13, FW_NORMAL);
    g_app.f_small   = make_font(L"Segoe UI", 12, FW_NORMAL);
    g_app.f_tiny    = make_font(L"Segoe UI", 11, FW_SEMIBOLD);
    g_app.f_mono    = make_font(L"Consolas", 14, FW_BOLD);
    g_app.f_mono_sm = make_font(L"Consolas", 12, FW_NORMAL);
    g_app.edit_brush = CreateSolidBrush(rgb_to_cref(C_SURFACE));

    WNDCLASSEXW wc;
    memset(&wc, 0, sizeof(wc));
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = gui_wndproc;
    wc.hInstance = GetModuleHandleW(NULL);
    wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc.lpszClassName = L"BloodDeskMainWnd";
    RegisterClassExW(&wc);

    int sw = GetSystemMetrics(SM_CXSCREEN), sh = GetSystemMetrics(SM_CYSCREEN);
    int ww = dp(824), wh = dp(660);
    g_app.hwnd = CreateWindowExW(
        0, wc.lpszClassName, L"BloodDesk",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        (sw - ww) / 2 > 0 ? (sw - ww) / 2 : 60,
        (sh - wh) / 2 > 0 ? (sh - wh) / 2 : 60,
        ww, wh, NULL, NULL, wc.hInstance, NULL);
    if (!g_app.hwnd) {
        if (g_app.upd_stop_evt) { CloseHandle(g_app.upd_stop_evt); g_app.upd_stop_evt = NULL; }
        if (g_app.edit_brush) DeleteObject(g_app.edit_brush);
        DeleteObject(g_app.f_serif); DeleteObject(g_app.f_serif_it); DeleteObject(g_app.f_h1); DeleteObject(g_app.f_h2);
        DeleteObject(g_app.f_body); DeleteObject(g_app.f_small); DeleteObject(g_app.f_tiny);
        DeleteObject(g_app.f_mono); DeleteObject(g_app.f_mono_sm);
        return -1;
    }

    BOOL dark = TRUE;
    DwmSetWindowAttribute(g_app.hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));
    COLORREF cap_col = rgb_to_cref(C_BG);
    COLORREF bdr_col = rgb_to_cref(C_BORDER);
    COLORREF txt_col = rgb_to_cref(C_SEC);
    DwmSetWindowAttribute(g_app.hwnd, DWMWA_CAPTION_COLOR, &cap_col, sizeof(cap_col));
    DwmSetWindowAttribute(g_app.hwnd, DWMWA_BORDER_COLOR, &bdr_col, sizeof(bdr_col));
    DwmSetWindowAttribute(g_app.hwnd, DWMWA_TEXT_COLOR, &txt_col, sizeof(txt_col));

    // Start host & internet tunnel BEFORE ShowWindow so QR arrives in ~250 ms!
    cleanup_old_exe();
    start_host_process();
    start_internet_default();
    g_app.fast_poll = 1;
    SetTimer(g_app.hwnd, ID_TIMER_POLL, 25, NULL);

    g_app.app_icon = create_brand_icon(32);
    if (g_app.app_icon) {
        SendMessageW(g_app.hwnd, WM_SETICON, ICON_SMALL, (LPARAM)g_app.app_icon);
        SendMessageW(g_app.hwnd, WM_SETICON, ICON_BIG, (LPARAM)g_app.app_icon);
    }

    g_app.edit_remote = CreateWindowExW(
        0, L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
        0, 0, 200, 24,
        g_app.hwnd, (HMENU)(INT_PTR)ID_EDIT_REMOTE, wc.hInstance, NULL);
    SendMessageW(g_app.edit_remote, WM_SETFONT, (WPARAM)g_app.f_body, TRUE);
    SendMessageW(g_app.edit_remote, EM_SETLIMITTEXT, 255, 0);
    g_app.orig_remote_proc = (WNDPROC)SetWindowLongPtrW(g_app.edit_remote, GWLP_WNDPROC, (LONG_PTR)edit_subproc);

    g_app.edit_pass = CreateWindowExW(
        0, L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL | ES_PASSWORD,
        0, 0, 180, 22,
        g_app.hwnd, (HMENU)(INT_PTR)ID_EDIT_PASS, wc.hInstance, NULL);
    SendMessageW(g_app.edit_pass, WM_SETFONT, (WPARAM)g_app.f_body, TRUE);
    SendMessageW(g_app.edit_pass, EM_SETLIMITTEXT, 127, 0);
    g_app.orig_pass_proc = (WNDPROC)SetWindowLongPtrW(g_app.edit_pass, GWLP_WNDPROC, (LONG_PTR)edit_subproc);

    g_app.edit_relay = CreateWindowExW(
        0, L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
        0, 0, 180, 20,
        g_app.hwnd, (HMENU)(INT_PTR)ID_EDIT_RELAY, wc.hInstance, NULL);
    SendMessageW(g_app.edit_relay, WM_SETFONT, (WPARAM)g_app.f_body, TRUE);
    SendMessageW(g_app.edit_relay, EM_SETLIMITTEXT, 191, 0);
    if (g_app.relay[0]) {
        wchar_t wr[192] = {0};
        MultiByteToWideChar(CP_UTF8, 0, g_app.relay, -1, wr, 192);
        SetWindowTextW(g_app.edit_relay, wr);
    }
    g_app.orig_relay_proc = (WNDPROC)SetWindowLongPtrW(g_app.edit_relay, GWLP_WNDPROC, (LONG_PTR)edit_subproc);

    g_app.edit_rename = CreateWindowExW(
        0, L"EDIT", L"",
        WS_CHILD | ES_AUTOHSCROLL,
        0, 0, 180, 20,
        g_app.hwnd, (HMENU)(INT_PTR)ID_EDIT_RENAME, wc.hInstance, NULL);
    SendMessageW(g_app.edit_rename, WM_SETFONT, (WPARAM)g_app.f_body, TRUE);
    SendMessageW(g_app.edit_rename, EM_SETLIMITTEXT, 63, 0);
    g_app.orig_rename_proc = (WNDPROC)SetWindowLongPtrW(g_app.edit_rename, GWLP_WNDPROC, (LONG_PTR)edit_subproc);

    layout_edit_controls();
    ShowWindow(g_app.hwnd, SW_SHOW);
    UpdateWindow(g_app.hwnd);
    SetProcessWorkingSetSize(GetCurrentProcess(), (SIZE_T)-1, (SIZE_T)-1);

    HANDLE uth = CreateThread(NULL, 0, check_update_thread, (LPVOID)g_app.hwnd, 0, NULL);
    if (uth) CloseHandle(uth);

    MSG m;
    while (GetMessageW(&m, NULL, 0, 0) > 0) {
        if (m.message == WM_KEYDOWN) {
            HWND fe = GetFocus();
            int edit_focus = (fe == g_app.edit_remote || fe == g_app.edit_pass || fe == g_app.edit_relay || fe == g_app.edit_rename);
            if (edit_focus && (GetKeyState(VK_CONTROL) & 0x8000) && !(GetKeyState(VK_MENU) & 0x8000)) {
                if (m.wParam == VK_BACK) {
                    DWORD sel_start = 0, sel_end = 0;
                    SendMessageW(fe, EM_GETSEL, (WPARAM)&sel_start, (LPARAM)&sel_end);
                    int start = (int)sel_start, end = (int)sel_end;
                    if (start > end) { int tmp = start; start = end; end = tmp; }
                    if (start == end) {
                        wchar_t buf[512];
                        int len = GetWindowTextW(fe, buf, 512);
                        if (len < 0) len = 0;
                        if (end > len) end = len;
                        start = end;
                        while (start > 0 && (buf[start - 1] == L' ' || buf[start - 1] == L'\t')) start--;
                        while (start > 0 && buf[start - 1] != L' ' && buf[start - 1] != L'\t') start--;
                        SecureZeroMemory(buf, sizeof(buf));
                    }
                    if (end > start) {
                        SendMessageW(fe, EM_SETSEL, (WPARAM)start, (LPARAM)end);
                        SendMessageW(fe, EM_REPLACESEL, TRUE, (LPARAM)L"");
                    }
                    continue;
                }
                if (m.wParam >= 'A' && m.wParam <= 'Z') {
                    if (m.wParam == 'A') {
                        SendMessageW(fe, EM_SETSEL, 0, -1);
                        continue;
                    }
                    if (m.wParam != 'C' && m.wParam != 'V' && m.wParam != 'X' && m.wParam != 'Z' && m.wParam != 'Y') continue;
                }
            }
            FocusId fid = g_app.focus_id;
            if (fid != FOCUS_NONE && !focus_is_edit(fid) && (m.wParam == VK_RETURN || m.wParam == VK_SPACE)) {
                if (!(m.lParam & 0x40000000)) on_action(focus_action(fid));
                continue;
            }
            if (m.wParam == VK_RETURN) {
                if (GetFocus() == g_app.edit_remote) { on_action(ACT_CONNECT); continue; }
                if (GetFocus() == g_app.edit_pass) { on_action(ACT_SAVE_PASS); continue; }
                if (GetFocus() == g_app.edit_relay) { on_action(ACT_SAVE_RELAY); continue; }
                if (GetFocus() == g_app.edit_rename) { finish_rename_recent(1); focus_clear(); continue; }
            } else if (m.wParam == VK_TAB) {
                FocusId cur = g_app.focus_id;
                int dir = (GetKeyState(VK_SHIFT) & 0x8000) ? -1 : 1;
                if (cur == FOCUS_EDIT_RENAME || GetFocus() == g_app.edit_rename) {
                    if (cur == FOCUS_NONE) cur = FOCUS_EDIT_RENAME;
                    finish_rename_recent(1);
                }
                focus_set(focus_step(cur, dir));
                continue;
            } else if (m.wParam == VK_ESCAPE) {
                if (g_app.focus_id == FOCUS_EDIT_RENAME || GetFocus() == g_app.edit_rename) finish_rename_recent(0);
                focus_clear();
                continue;
            }
        }
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }

    if (g_app.upd_stop_evt) { CloseHandle(g_app.upd_stop_evt); g_app.upd_stop_evt = NULL; }
    if (g_app.app_icon) DestroyIcon(g_app.app_icon);
    if (g_app.dib) DeleteObject(g_app.dib);
    if (g_app.mem_dc) DeleteDC(g_app.mem_dc);
    DeleteObject(g_app.edit_brush);
    DeleteObject(g_app.f_serif); DeleteObject(g_app.f_serif_it); DeleteObject(g_app.f_h1); DeleteObject(g_app.f_h2);
    DeleteObject(g_app.f_body); DeleteObject(g_app.f_small); DeleteObject(g_app.f_tiny);
    DeleteObject(g_app.f_mono); DeleteObject(g_app.f_mono_sm);
    return 0;
}
