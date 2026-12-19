

#include "includes/famine.h"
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
		return (NULL);
	new_node->data = malloc(struct_size);
	if (!new_node->data)
	{
		free(new_node);
		return (NULL);
	}
	fread(new_node->data, sizeof(char), struct_size, stream);
	if (ferror(stream))
	{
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
