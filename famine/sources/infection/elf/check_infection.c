
#include "includes/elf.h"
#include "includes/famine.h"
#include "includes/linked_list.h"
#include <string.h>

#define CHECK_BUFFER_SIZE 1024

/*
 * @name   getShStrTab
 * @brief  This function will on the section header linked list and go search
 *         for the shstrndx section using the shstrndx get from the ELF header
 * @param  shstrndx the index to shstrndx section
 * @param  sectionHeader the linked list who contain every element of the section
 *         header
 * @return A pointer to the raw Elf32_Shdr/Elf64_Shdr of the shstrtab section
 *         or NULL if it wasnt found
 */
static const void	*getShStrTab(u16_t shstrndx, t_ll *sectionHeader)
{
	u32_t	i = 0;

	if (!sectionHeader)
		return (NULL);

	for (t_ll *node = sectionHeader ; node ; node = node->next)
	{
		if (i == shstrndx)
			return (node->data);
		i++;
	}
	return (NULL);
}

/*
 * @name   bufferHasSignature
 * @brief  Check if our signature (NUL terminator included) is present in the
 *         given buffer
 * @param  buf the buffer to search in
 * @param  size the number of valid bytes inside buf
 * @return True if the signature was found, False otherwise
 */
static bool	bufferHasSignature(const char *buf, size_t size)
{
	size_t	sig_len;
	size_t	i;

	sig_len = sizeof(SIGNATURE);
	if (size < sig_len)
		return (false);
	i = 0;
	while (i + sig_len <= size)
	{
		if (memcmp(buf + i, SIGNATURE, sig_len) == 0)
			return (true);
		i++;
	}
	return (false);
}

/*
 * @name   checkInfectionElf
 * @brief  This function check if an ELF file was already infected before or not
 * @detail Our signature is appended in the .shstrtab section by appendToshstr
 *         and is used as the name of the injected section. So we just read the
 *         content of the .shstrtab section from the file and search for our
 *         signature inside it. We search on the exact signature size (the '\0'
 *         terminator included) to avoid matching a longer section name that
 *         would only start with our signature. The section is read by chunk of
 *         CHECK_BUFFER_SIZE bytes to avoid allocating the whole .shstrtab (who
 *         can be quite big on some binaries) for a simple presence check. The
 *         last (signature size - 1) bytes of each chunk are kept at the start
 *         of the buffer for the next read so a signature straddling a chunk
 *         boundary is still detected.
 * @param  stream the stream to the ELF file we want check
 * @param  info the struct who contain every information such as the ELF header,
 *         the linked list with every section and more.
 * @return True if the file was already infected or if a error happend, False
 *         if the file wasnt infected
 */
bool	checkInfectionElf(FILE *stream, t_elf **info)
{
	const void	*shstrtab_raw;
	t_elf_shdr	shstrtab;
	char		buf[CHECK_BUFFER_SIZE + sizeof(SIGNATURE)];
	size_t		remaining;
	size_t		total;
	size_t		carry;
	size_t		sig_len;
	size_t		want;

	if (!stream || !info || !*info)
		return (true);

	shstrtab_raw = getShStrTab((*info)->header.e_shstrndx, (*info)->section_header);
	if (!shstrtab_raw)
		return (true);
	shstrtab = readSectionHeader(shstrtab_raw, (*info)->bits);

	remaining = (size_t)shstrtab.sh_size;
	sig_len = sizeof(SIGNATURE);
	if (remaining < sig_len)
		return (false);
	if (fseek(stream, (long)shstrtab.sh_offset, SEEK_SET) != 0)
		return (true);

	carry = 0;
	while (remaining > 0)
	{
		want = remaining;
		if (want > CHECK_BUFFER_SIZE)
			want = CHECK_BUFFER_SIZE;
		if (fread(buf + carry, sizeof(char), want, stream) != want
			|| ferror(stream))
			return (true);
		total = carry + want;
		if (bufferHasSignature(buf, total))
			return (true);
		remaining -= want;
		if (remaining == 0)
			break ;
		if (total >= sig_len)
			carry = sig_len - 1;
		else
			carry = total;
		memmove(buf, buf + total - carry, carry);
	}
	return (false);
}
