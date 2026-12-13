# sm_tracer

Standalone framed trace transport for embedded C, extracted from
[`sm_hsm`](https://github.com/Mengrendufu/sm_hsm). It has no dependency on the
HSM core and can be used by any active object that needs a small, bounded trace
stream.

The GitHub repository is named `sm_tracer_lib` because `sm_tracer` is already
used by a separate serial tool.

## Highlights

- **Fixed-block memory pool** for trace records, allocated entirely from
  caller-provided storage
- **Ring-buffer queue** between producers and the byte-oriented flush path
- **Framed output** with `0x7E` delimiters, escaping for `0x7E` / `0x7D`,
  sequence numbering, and checksum
- **Bounded work per call**: `SM_Tracer_idle()` emits at most one byte
- **Portable** through `sm_port.h` and the `SMT_REET` /
  `SMT_CRITICAL_SECTION_*` macros
- **No dynamic allocation** and no dependency on the HSM core

## Repository layout

```text
sm_tracer_lib/
├── include/
│   └── sm_tracer.h   # Tracer API and trace macros
├── src/
│   └── sm_tracer.c   # Tracer implementation
├── examples/
│   ├── ports/
│   │   ├── dbc_assert.h # Vendored QuantumLeaps DBC (MIT)
│   │   └── sm_port.h    # Host-side port example
│   └── src/
│       └── bsp.c        # Reference DBC and flush hooks
├── LICENSE
└── README.md
```

The tracer sources use `SM_REQUIRE` / `SM_ENSURE` / `SM_DEFINE_MODULE`; the port
supplies them. The host port maps them onto the vendored QuantumLeaps
[`dbc_assert.h`](https://github.com/QuantumLeaps/DBC-for-embedded-C) (MIT).

## API

```c
void SM_Tracer_ctor(SM_Tracer * const me,
                    void * const poolSto, unsigned int poolSize,
                    unsigned char blockSize,
                    void * const qSto, unsigned char qLen);

void SM_Tracer_idle(SM_Tracer * const me);
```

- `poolSto` / `poolSize` describe the record pool storage.
- `blockSize` is the largest record (`record id + length + payload`) to store.
- `qSto` / `qLen` describe the pending-record ring; each slot holds one
  `void *`.
- `SM_Tracer_idle()` must be called repeatedly from a background loop, timer,
  or ISR. Each call flushes at most one byte, and the tracer leaves an
  in-progress frame only when its block has been fully returned to the pool.

The default instance is `SM_Tracer_inst`.

### Emitting a record

```c
SM_TRACE_BEGIN(rec_id, data_len);
SM_TRACE_PAYLOAD_BE(byte_value);
SM_TRACE_END(0);
```

`SM_TRACE_BEGIN` acquires a block from the pool. If the pool is exhausted the
payload macros become no-ops and `SM_TRACE_END` pushes nothing. A record must
fit in one block: `data_len + 2 <= blockSize`.

`SM_Tracer_escFlush()` is public so a BSP can reuse the same escaping rules
for its own framed output.

## Porting

The library includes `sm_port.h`, which the target project supplies. The
example in `examples/ports/sm_port.h` is intentionally minimal.

### Configuration macros

These are defined by `sm_tracer.h` when the port does not provide them:

| Macro | Purpose | Default |
|---|---|---|
| `SMT_REET` | reentrancy / calling qualifier | empty |
| `SMT_CRITICAL_SECTION_ENTRY()` | enter a protected region | no-op |
| `SMT_CRITICAL_SECTION_EXIT()` | leave a protected region | no-op |

For bare-metal or RTOS targets, map the critical-section macros to interrupt
masking or an OS-specific lock so pool and queue updates stay consistent.

### Required hooks

```c
void SM_Tracer_flushByte_(unsigned char byte_);
```

`SM_Tracer_flushByte_()` is the final byte sink: UART, SWO, semihosting, USB
CDC, RTT, or any other byte stream. `examples/src/bsp.c` shows a host
implementation.

### Contract macros

`sm_port.h` must define the contract macros used by the tracer:

```c
SM_REQUIRE(cond_);
SM_ENSURE(cond_);
SM_ERROR(label_);
SM_DEFINE_MODULE(name_);
```

The host port maps them to `dbc_assert.h`; `examples/src/bsp.c` implements
`DBC_fault_handler()`.

## Build check

There is no build system yet. The following object builds were verified with a
GCC-like toolchain:

```bash
gcc -std=c99 -Wall -Wextra -Iinclude -Iexamples/ports -c src/sm_tracer.c
gcc -std=c99 -Wall -Wextra -Iinclude -Iexamples/ports -c examples/src/bsp.c
```

Link `bsp.c` or provide `SM_Tracer_flushByte_()` and `DBC_fault_handler()` to
resolve the tracer's external references.

## License

This project is licensed under **WTFPL v2**. See [`LICENSE`](./LICENSE).
