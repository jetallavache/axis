#ifndef SRC_PG_DATASET_STORE_H_
#define SRC_PG_DATASET_STORE_H_

#include <gtk/gtk.h>

#include "pg_dataset_interface.h"

G_BEGIN_DECLS

#define PG_TYPE_DATASET_STORE (pg_dataset_store_get_type())

G_DECLARE_DERIVABLE_TYPE(PGDatasetStore, pg_dataset_store, PG, DATASET_STORE,
                         GObject)

struct _PGDatasetStoreClass {
  GObjectClass parent;
};

PGDatasetStore *pg_dataset_store_new(GtkTreeModel *tree_model);

G_END_DECLS

#endif  // SRC_PG_DATASET_STORE_H_
