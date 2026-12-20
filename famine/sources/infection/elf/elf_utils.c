
#include "includes/famine.h"
#include <linux/elf.h>
#include <stdbool.h>
#include <unistd.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/*
 * @name   readHeaderTable
 * @brief  This function will read a ELF Header Table and place the content of
 *         that table on a linked list of type t_ll. The caller function must
 *         place the stream cursor at the right place before hoping on that function
 * @param  header_lst a pointer to pointer to the head of the linked list where the
 *         entry will be stored
 * @param  stream the file where read the data
 * @param  struct_size the size of the structure where the readed data will be putted
 * @return It can return NULL if a read/allocation failed or the pointer to the head
 *         of the list
 */
void	*readHeaderTableEntry(t_ll **header_lst, FILE *stream, const size_t struct_size)
{
	t_ll	*new_node = createEmptyNode();

	if (!new_node)
	{
		fprintf(stderr, "Error: Failed to allocated memory for a new node\n");
		return (NULL);
	}
	new_node->data = malloc(struct_size);
	if (!new_node->data)
	{
		fprintf(stderr, "Error: Failed to allocated memory for a new node data\n");
		free(new_node);
		return (NULL);
	}
	fread(new_node->data, sizeof(char), struct_size, stream);
	if (ferror(stream))
	{
		fprintf(stderr, "Error: Failed to read the content of a header table\n");
		free(new_node->data);
		free(new_node);
		return (NULL);
	}
	appendNodeEnd(header_lst, new_node);
	return(*header_lst);
}

/*
 * @name   readHeaderTable
 * @brief  Wrapper for the readHeaderTableEntry function who getther every
 *         entry on a header table and put everything a linked list
 * @param  stream the stream itself who is the ELF binary to patch
 * @param  struct_size the size of the structure where the data will be stored
 * @param  number_of_entry the number of entry available on the table
 * @param  starting_offset the location on the file of the header table
 * @return NULL if something goes wrong or the well formed linked list with
 *         every data on it
 */
void	*readHeaderTable(FILE *stream, const size_t struct_size, const size_t number_of_entry, const size_t starting_offset)
{
	t_ll	*head = NULL;

	fseek(stream, starting_offset, SEEK_SET);
	for (size_t i = 0;i < number_of_entry;i++)
	{
		if (!readHeaderTableEntry(&head, stream, struct_size))
		{
			destroyList(&head);
			return (NULL);
		}
	}
	return (head);
}
/*
 * @name   calculate_align
 * @brief  This function calculate if needed the align
 * @param  number the number we want align
 * @param  align_to the number we want align or number
 * @return The alignement of our param "number"
 */
size_t	calculate_align(size_t number, size_t align_to)
{
	return ((number + align_to - 1) & ~(align_to - 1));
}
/*
 * @name   calculate_vaddr
 * @brief  This function allow us to calculate the virtual address of our segment to
 *
 */
u64_t	calculate_vaddr(t_elf64 *info)
{
	u64_t	vaddr_max = 0;

	// We iterate through every entry of the program header to find every PT_LOAD
	// type to calculate our section virtual address
	for (t_ll *node = info->program_header ; node ; node = node->next)
	{
		Elf64_Phdr	*ph = node->data;

		if (ph->p_type == PT_LOAD)
		{
			u64_t	end = ph->p_vaddr + ph->p_memsz;
			// If we found an address hwo are higher than our calculated before address
			if (end > vaddr_max)
				vaddr_max = end;
		}
	}
	return (calculate_align(vaddr_max, 0x1000));
}
/*
 * @name   addPadding
 * @brief  Add zeros between the start location and the end location
 * @param  stream the stream to write the padding
 * @param  padd how many zeros should we write on the file
 * @return true if the padding where well added, false if not
 * @note   The caller should seek to the right place where to write the padding
 *         before entring the function.
 */
bool	addpadding(FILE *stream, size_t padd)
{
	while (padd > 0)
	{
		if (fputc('\0', stream) == EOF)
			return (false);
		padd--;
	}
	return (true);
}
/*
 * @name   searchSegmentByType
 * @brief  This function will search on the linked list t_ll
 * @return It return the first a Elf64_Phdr/Elf32_Phdr with the first segment with
 *         the type that we have searched
 */
void	*searchSegmentByType(t_ll *head, Elf64_Word searching_type)
{
	for (t_ll *node = head ; node ; node = node->next)
	{
		Elf64_Phdr *ph = node->data;

		if (ph->p_type == searching_type)
			return (ph);
	}
	return (NULL);
}
