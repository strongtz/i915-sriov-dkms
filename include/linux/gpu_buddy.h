#ifndef __BACKPORT_LINUX_GPU_BUDDY_H__
#define __BACKPORT_LINUX_GPU_BUDDY_H__
#if __has_include_next(<linux/gpu_buddy.h>)
#define IDB_GPU_BUDDY_NATIVE
#include_next <linux/gpu_buddy.h>
#else
#include <drm/drm_buddy.h>
#define gpu_buddy drm_buddy
#define gpu_buddy_block drm_buddy_block
#define gpu_buddy_block_trim drm_buddy_block_trim
#define gpu_buddy_alloc_blocks drm_buddy_alloc_blocks
#define gpu_buddy_block_offset drm_buddy_block_offset
#define gpu_buddy_block_size drm_buddy_block_size
#define gpu_buddy_free_list drm_buddy_free_list
#define gpu_buddy_init drm_buddy_init
#define gpu_buddy_fini drm_buddy_fini
#define GPU_BUDDY_TOPDOWN_ALLOCATION DRM_BUDDY_TOPDOWN_ALLOCATION
#define GPU_BUDDY_CONTIGUOUS_ALLOCATION DRM_BUDDY_CONTIGUOUS_ALLOCATION
#define GPU_BUDDY_RANGE_ALLOCATION DRM_BUDDY_RANGE_ALLOCATION
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(7, 2, 0)
#ifdef CONFIG_LOCKDEP
/**
 * gpu_buddy_driver_set_lock() - Set the lock protecting accesses to GPU BUDDY
 * @mm: Pointer to GPU buddy structure.
 * @lock: the lock used to protect the gpu buddy. The locking primitive
 * must contain a dep_map field.
 *
 * Call this to annotate gpu_buddy APIs which access/modify gpu_buddy manager
 */
#define gpu_buddy_driver_set_lock(mm, lock) \
	do { \
		struct gpu_buddy *__mm = (mm); \
		if (!WARN(__mm->lock_dep_map, "GPU BUDDY MM lock should be set only once.")) \
			__mm->lock_dep_map = &(lock)->dep_map; \
	} while (0)
#else
#define gpu_buddy_driver_set_lock(mm, lock) do { (void)(mm); (void)(lock); } while (0)
#endif
#endif

#ifdef IDB_GPU_BUDDY_NATIVE
#if LINUX_VERSION_CODE < KERNEL_VERSION(7, 3, 0)
static inline struct gpu_buddy_block *
gpu_buddy_allocated_addr_to_block(struct gpu_buddy *mm, u64 addr)
{
	LIST_HEAD(dfs);
	struct gpu_buddy_block *block;
	u64 end = addr + mm->chunk_size - 1;
	int i;

	for (i = 0; i < mm->n_roots; ++i)
		list_add_tail(&mm->roots[i]->tmp_link, &dfs);

	do {
		u64 block_start, block_end;

		block = list_first_entry_or_null(&dfs, struct gpu_buddy_block,
						 tmp_link);
		if (!block)
			break;

		list_del(&block->tmp_link);
		block_start = gpu_buddy_block_offset(block);
		block_end = block_start + gpu_buddy_block_size(mm, block) - 1;

		if (end < block_start || addr > block_end)
			continue;

		if ((block->header & GPU_BUDDY_HEADER_STATE) ==
		    GPU_BUDDY_ALLOCATED)
			return block;
		if (gpu_buddy_block_is_free(block))
			return NULL;

		list_add(&block->right->tmp_link, &dfs);
		list_add(&block->left->tmp_link, &dfs);
	} while (1);

	return ERR_PTR(-ENXIO);
}
#endif
#else
#if LINUX_VERSION_CODE < KERNEL_VERSION(7, 3, 0)
static inline struct gpu_buddy_block *
gpu_buddy_allocated_addr_to_block(struct gpu_buddy *mm, u64 addr)
{
	LIST_HEAD(dfs);
	struct gpu_buddy_block *block;
	u64 end = addr + mm->chunk_size - 1;
	int i;

	for (i = 0; i < mm->n_roots; ++i)
		list_add_tail(&mm->roots[i]->tmp_link, &dfs);

	do {
		u64 block_start, block_end;

		block = list_first_entry_or_null(&dfs, struct gpu_buddy_block,
						 tmp_link);
		if (!block)
			break;

		list_del(&block->tmp_link);
		block_start = drm_buddy_block_offset(block);
		block_end = block_start + drm_buddy_block_size(mm, block) - 1;

		if (end < block_start || addr > block_end)
			continue;

		if (drm_buddy_block_is_allocated(block))
			return block;
		if (drm_buddy_block_is_free(block))
			return NULL;

		list_add(&block->right->tmp_link, &dfs);
		list_add(&block->left->tmp_link, &dfs);
	} while (1);

	return ERR_PTR(-ENXIO);
}
#endif
#endif

#endif