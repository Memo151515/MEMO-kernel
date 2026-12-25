/* MNG/MEMO x86_64 - UEFI bootstrap stub (experimental, optional).
 *
 * Built only with:  make ARCH=x86_64 UEFI=1
 *
 * MBoot (BIOS) remains the default, fully supported boot path and is unchanged.
 * This file is the beginning of a UEFI path: a UEFI loader that loads the
 * kernel flat image would call efi_main(ImageHandle, SystemTable) (the
 * Microsoft x64 ABI registers RCX=image handle, RDX=system table). The stub
 * records those pointers so a later milestone can hand over an EFI memory map
 * as a boot_info block before ExitBootServices().
 *
 * Booting continues through the existing boot.asm long-mode entry, so nothing
 * about the kernel's real-mode start changes. A full UEFI hand-over (GOP
 * framebuffer, E820 memory map -> boot_info at 0x5000) is on the roadmap.
 */

#include <memo/kernel.h>

/* Minimal EFI definitions — no edk2 headers needed to compile this stub. */
typedef unsigned long long efi_status_t;        /* 0 == EFI_SUCCESS */
typedef void              *efi_handle_t;

struct efi_table_header {
    unsigned long long signature;
    unsigned int revision;
    unsigned int header_size;
    unsigned int crc32;
    unsigned int reserved;
} __packed;

struct efi_simple_text_output_protocol {
    unsigned long long pad_reset;               /* void *Reset (unused here) */
    efi_status_t (*output_string)(void *this, const unsigned short *string);
} __packed;

struct efi_system_table {
    struct efi_table_header hdr;
    char                    pad_vendor[48];     /* firmware vendor, etc. */
    struct efi_simple_text_output_protocol *con_out;
    /* ... real table is much larger; we only touch ConOut */
} __packed;

/* Exported for future ExitBootServices / boot_info construction. */
efi_handle_t  g_efi_image_handle;
struct efi_system_table *g_efi_system_table;

static void efi_print_banner(void)               /* best-effort via ConOut */
{
    struct efi_simple_text_output_protocol *con_out;
    unsigned short wide[32];
    unsigned int i;
    const char *s = "MNG/MEMO " MEMO_VERSION " UEFI stub ready\r\n";
    if (!g_efi_system_table || !g_efi_system_table->con_out) return;
    con_out = g_efi_system_table->con_out;
    if (!con_out->output_string) return;
    for (i = 0; s[i] && i < 30; i++) wide[i] = (unsigned short)s[i];
    wide[i] = 0;
    con_out->output_string(con_out, wide);
}

/* Called by a UEFI loader: RCX=image handle, RDX=system table (x64 ABI).
 * We remember both, print a banner, then return 0 (EFI_SUCCESS).
 * ExitBootServices() and boot_info construction are the next milestone. */
efi_status_t efi_main(efi_handle_t image_handle, struct efi_system_table *system_table)
{
    g_efi_image_handle   = image_handle;
    g_efi_system_table   = system_table;
    efi_print_banner();
    return 0;
}
