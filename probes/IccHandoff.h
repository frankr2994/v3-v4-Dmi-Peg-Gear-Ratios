
/* Read clock-related fields from the F23c GUID extension HOB. DXE can refresh this data. */
struct ConfigurationEntry {
    struct Guid guid;
    const void *data;
};
static const struct Guid hob_list_guid =
    {0x7739f24c,0x93d7,0x11d4,{0x9a,0x3a,0x00,0x90,0x27,0x3f,0xc1,0x4d}};
static const struct Guid clock_hob_guid =
    {0x9ebf6cc1,0xb7cd,0x4d6d,{0xaa,0xc9,0x66,0x57,0x55,0x18,0x3a,0x18}};

static uint64_t handoff_word(const uint8_t *p,unsigned width)
{
    uint64_t value = 0;
    for (unsigned i=0;i<width;++i) value |= (uint64_t)p[i] << (i*8);
    return value;
}

static int handoff_guid_matches(const uint8_t *bytes,const struct Guid *guid)
{
    const uint8_t *expected = (const uint8_t *)guid;
    for (unsigned i=0;i<16;++i) if (bytes[i] != expected[i]) return 0;
    return 1;
}

static const uint8_t *handoff_list(const struct SystemTable *table)
{
    if (table->config_count > 1024 || !table->config_table) return NULL;
    const struct ConfigurationEntry *entries = table->config_table;
    for (size_t i=0;i<table->config_count;++i)
        if (handoff_guid_matches((const uint8_t *)&entries[i].guid,&hob_list_guid))
            return entries[i].data;
    return NULL;
}

typedef struct {
    const uint8_t *clock;
    unsigned length;
    uint32_t boot_mode;
    unsigned matches;
} HandoffResult;

static int scan_handoffs(const uint8_t *list,HandoffResult *result)
{
    if (!list || handoff_word(list,2) != 1 || handoff_word(list+2,2) < 0x38) return 0;
    uintptr_t start = (uintptr_t)list, end = (uintptr_t)handoff_word(list+0x30,8);
    if (end < start || end-start < 0x38 || end-start > 16*1024*1024) return 0;
    result->boot_mode = (uint32_t)handoff_word(list+0xc,4);
    for (size_t offset=0;offset <= end-start;) {
        const uint8_t *record = list+offset;
        unsigned type = (unsigned)handoff_word(record,2);
        unsigned length = (unsigned)handoff_word(record+2,2);
        if (type == 0xffff) return length == 8;
        if (length < 8 || length > end-start-offset) return 0;
        if (type == 4 && length >= 24 && handoff_guid_matches(record+8,&clock_hob_guid)) {
            result->clock = record;
            result->length = length;
            ++result->matches;
        }
        offset += length;
    }
    return 0;
}

static void log_handoff(const struct SystemTable *table)
{
    tee(L"\r\n[Firmware handoff]\r\n");
    HandoffResult report = {0};
    if (!scan_handoffs(handoff_list(table),&report)) {
        tee(L"Firmware handoff list unavailable or invalid. Continuing with live clock readback.\r\n");
        return;
    }
    hex_line(L"PHIT boot mode: ",report.boot_mode,8,1);
    hex_line(L"Matching clock handoff records: ",report.matches,4,1);
    if (report.matches != 1) return;
    hex_line(L"Clock HOB length: ",report.length,4,1);
    if (report.length < 0x23fc || report.length > 0x2400) {
        tee(L"Handoff layout does not match the traced F23c record.\r\n");
        return;
    }
    const uint8_t *p = report.clock;
    hex_line(L"HOB[06C9] gear rejection byte: ",p[0x6c9],2,1);
    hex_line(L"HOB[06D7] base-clock capability: ",p[0x6d7],2,1);
    hex_line(L"HOB[06D8] gear capability: ",p[0x6d8],2,1);
    uint32_t flags = (uint32_t)handoff_word(p+0x23cc,4);
    hex_line(L"HOB[23CC] clock-path flags: ",flags,8,1);
    hex_line(L"  bit 11 (set on entry toward H_GS write): ",(flags>>11)&1,1,1);
    hex_line(L"HOB[23F4] stage record: ",handoff_word(p+0x23f4,4),8,0);
    hex_line(L"HOB[23F8] ancillary record bytes: ",handoff_word(p+0x23f8,4),8,0);
    tee(L"These are retained handoff bytes. DXE can rewrite the same fields.\r\n");
}
