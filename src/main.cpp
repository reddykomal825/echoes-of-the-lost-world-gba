#include <stdint.h>

static volatile uint16_t* const REG_DISPCNT = reinterpret_cast<volatile uint16_t*>(0x04000000);
static volatile uint16_t* const REG_VCOUNT  = reinterpret_cast<volatile uint16_t*>(0x04000006);
static volatile uint16_t* const REG_KEYINPUT = reinterpret_cast<volatile uint16_t*>(0x04000130);
static volatile uint16_t* const VRAM = reinterpret_cast<volatile uint16_t*>(0x06000000);

static constexpr int SCREEN_W = 240;
static constexpr int SCREEN_H = 160;
static constexpr uint16_t MODE3_BG2 = 0x0403;

static constexpr uint16_t KEY_A = 1 << 0;
static constexpr uint16_t KEY_B = 1 << 1;
static constexpr uint16_t KEY_START = 1 << 3;
static constexpr uint16_t KEY_RIGHT = 1 << 4;
static constexpr uint16_t KEY_LEFT = 1 << 5;
static constexpr uint16_t KEY_UP = 1 << 6;
static constexpr uint16_t KEY_DOWN = 1 << 7;

static constexpr uint16_t rgb(uint8_t r, uint8_t g, uint8_t b)
{
    return static_cast<uint16_t>((r & 31) | ((g & 31) << 5) | ((b & 31) << 10));
}

static inline uint16_t keys()
{
    return static_cast<uint16_t>(~(*REG_KEYINPUT)) & 0x03FF;
}

static void wait_vblank()
{
    while(*REG_VCOUNT >= 160) {}
    while(*REG_VCOUNT < 160) {}
}

static void clear(uint16_t color)
{
    for(int i = 0; i < SCREEN_W * SCREEN_H; ++i)
        VRAM[i] = color;
}

static void rect(int x, int y, int w, int h, uint16_t color)
{
    if(x < 0) { w += x; x = 0; }
    if(y < 0) { h += y; y = 0; }
    if(x + w > SCREEN_W) w = SCREEN_W - x;
    if(y + h > SCREEN_H) h = SCREEN_H - y;
    if(w <= 0 || h <= 0) return;

    for(int py = y; py < y + h; ++py)
    {
        volatile uint16_t* row = VRAM + py * SCREEN_W + x;
        for(int px = 0; px < w; ++px) row[px] = color;
    }
}

static void draw_title()
{
    clear(rgb(3, 7, 16));
    rect(18, 24, 204, 4, rgb(7, 20, 24));
    rect(28, 42, 184, 50, rgb(4, 13, 22));
    rect(35, 49, 170, 2, rgb(13, 25, 28));
    // Seven memory crystals.
    const uint16_t colors[7] = {
        rgb(8, 25, 12), rgb(28, 18, 5), rgb(8, 20, 30),
        rgb(25, 8, 18), rgb(12, 12, 30), rgb(25, 25, 8), rgb(22, 12, 25)
    };
    for(int i = 0; i < 7; ++i)
    {
        int x = 48 + i * 24;
        rect(x + 3, 58, 8, 16, colors[i]);
        rect(x + 5, 54, 4, 4, rgb(27, 27, 27));
        rect(x + 5, 74, 4, 3, rgb(18, 18, 18));
    }
    rect(36, 105, 168, 2, rgb(10, 18, 24));
    rect(55, 121, 130, 5, rgb(12, 23, 17));
    rect(78, 135, 84, 3, rgb(8, 15, 18));
    rect(95, 143, 50, 2, rgb(18, 24, 20));
}

static void draw_world(int player_x, int player_y, bool echo, bool show_hint)
{
    // Forest floor and layered clearings.
    clear(rgb(5, 16, 10));
    rect(0, 0, 240, 18, rgb(4, 12, 9));
    rect(0, 142, 240, 18, rgb(4, 12, 9));
    rect(12, 20, 216, 118, rgb(7, 21, 12));
    rect(20, 28, 200, 102, rgb(8, 24, 14));

    // Winding stone path.
    rect(0, 72, 240, 24, rgb(17, 19, 17));
    rect(34, 48, 30, 52, rgb(17, 19, 17));
    rect(150, 84, 38, 48, rgb(17, 19, 17));
    rect(54, 50, 18, 18, rgb(17, 19, 17));

    // Trees and shrubs.
    for(int i = 0; i < 10; ++i)
    {
        int x = 10 + i * 23;
        if(x > 225) x = 225;
        rect(x, 24, 11, 15, rgb(3, 10, 7));
        rect(x + 2, 21, 7, 12, rgb(8, 25, 12));
        rect(x + 4, 34, 3, 7, rgb(12, 8, 5));
        rect(x, 112, 12, 16, rgb(3, 10, 7));
        rect(x + 2, 109, 8, 13, rgb(7, 23, 11));
    }

    // Ancient memory stone. Echo reveals its glow.
    rect(72, 43, 12, 12, rgb(13, 13, 17));
    rect(75, 39, 6, 5, echo ? rgb(28, 27, 12) : rgb(16, 17, 19));
    if(echo)
    {
        rect(68, 38, 20, 2, rgb(24, 23, 10));
        rect(68, 57, 20, 2, rgb(24, 23, 10));
        rect(68, 40, 2, 17, rgb(24, 23, 10));
        rect(86, 40, 2, 17, rgb(24, 23, 10));
    }

    // Eldoria guide NPC.
    rect(169, 76, 10, 13, rgb(20, 11, 7));
    rect(171, 73, 6, 5, rgb(25, 19, 13));
    rect(171, 82, 6, 5, rgb(8, 17, 25));

    // Player: simple readable placeholder sprite.
    rect(player_x + 2, player_y, 8, 4, rgb(17, 12, 8));
    rect(player_x, player_y + 4, 12, 9, rgb(8, 16, 27));
    rect(player_x + 2, player_y + 5, 8, 5, rgb(23, 19, 13));
    rect(player_x + 1, player_y + 13, 4, 3, rgb(12, 9, 7));
    rect(player_x + 7, player_y + 13, 4, 3, rgb(12, 9, 7));

    // Compact HUD and interaction indicator.
    rect(4, 4, 66, 9, rgb(2, 8, 8));
    rect(7, 7, 42, 3, rgb(19, 5, 5));
    rect(7, 7, 34, 3, rgb(8, 24, 12));
    rect(184, 4, 52, 9, rgb(2, 8, 8));
    rect(188, 7, echo ? 34 : 20, 3, echo ? rgb(24, 22, 8) : rgb(10, 17, 20));

    if(show_hint)
    {
        rect(26, 145, 188, 10, rgb(2, 7, 12));
        rect(32, 148, 176, 2, rgb(17, 22, 18));
        rect(42, 152, 156, 1, rgb(9, 15, 20));
    }
}

int main()
{
    *REG_DISPCNT = MODE3_BG2;

    bool started = false;
    bool echo = false;
    bool show_hint = false;
    int player_x = 112;
    int player_y = 94;
    uint16_t previous = 0;

    draw_title();

    while(true)
    {
        wait_vblank();
        uint16_t current = keys();
        uint16_t pressed = current & static_cast<uint16_t>(~previous);
        previous = current;

        if(! started)
        {
            if(pressed & (KEY_A | KEY_START))
            {
                started = true;
                draw_world(player_x, player_y, echo, show_hint);
            }
            continue;
        }

        int next_x = player_x;
        int next_y = player_y;
        if(current & KEY_LEFT) next_x -= 2;
        if(current & KEY_RIGHT) next_x += 2;
        if(current & KEY_UP) next_y -= 2;
        if(current & KEY_DOWN) next_y += 2;

        if(next_x < 2) next_x = 2;
        if(next_x > 226) next_x = 226;
        if(next_y < 18) next_y = 18;
        if(next_y > 124) next_y = 124;

        // Keep the first prototype's large tree trunks and pond edge solid.
        bool blocked = (next_x < 22 && next_y < 62) ||
                       (next_x > 196 && next_y < 55) ||
                       (next_x < 18 && next_y > 105);
        if(! blocked)
        {
            player_x = next_x;
            player_y = next_y;
        }

        if(pressed & KEY_B) echo = ! echo;
        if(pressed & KEY_A) show_hint = ! show_hint;
        if(pressed & KEY_START)
        {
            started = false;
            draw_title();
            continue;
        }

        draw_world(player_x, player_y, echo, show_hint);
    }
}
