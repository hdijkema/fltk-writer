# Host-owned recovery boundary (design contract)

Writer exposes a validated checkpoint/import boundary; persistence remains host-owned. SQLite, encryption and ZC4 compatibility
belong to Anathrion. No component change authorizes rewriting an existing database.

The host takes a Snapshot on the owner thread, then passes that immutable value
to a background serializer. A checkpoint is one complete revision: text, identities,
authored page/style values and any supported future objects/preservation records
must come from that same snapshot. Transient LiveRange selections are excluded.
Do not read the live Document piecemeal while serializing. The snapshot may safely
outlive its Document, but the host owns/cancels/joins storage jobs.

The storage adapter owns a versioned serialization schema, encoding, size limits,
checksum, encryption and transaction/atomic-file publication. The current in-memory
struct layout is never a file format. Publish the saved-revision marker only after
durable success; an older worker completion must not replace a newer checkpoint.
Surface failures to the host and retain the last complete checkpoint. Reopening
must validate the entire checkpoint before publishing a recovered model.

Keep recovery history separate from in-memory undo. Retention may remove older
checkpoints after a newer one is safely published; failed cleanup must not damage
the current checkpoint. The implemented Document(checkpoint) import validates IDs, UTF-8, metadata, topology,
styles, dimensions and allocator frontier before publication. Typelior now implements
a versioned SQLite recovery adapter and process-level interruption/reopen tests.
See [the host implementation](../../typelior/docs/RECOVERY.md). Hardware power-loss
and storage-fault qualification remain open.
