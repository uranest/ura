# GPU

Local `~/.ura/deps/gpu@0.0.1` uses `Gpu::open()`. Vulkan, OpenCL, and CUDA use the same `open` call.

## Decision, 2026-12-28

`Gpu::open` stays. It matches `File::open`, `Window::open`, and `Llama::open`: one call goes live. There is no host or port. `new` then `connect` is not needed here.

```ura
use "@/core"
use "@/gpu"

gpu Gpu = match Gpu::open():
          case fail(why): io::fatal(why)
          case ok(got): got

io::out($"{gpu.name()}\n")
```

```text
Gpu::open()       go live; Vulkan, then OpenCL, then CUDA
gpu.name()        device name
```

```ura
vk Vulkan = match Vulkan::open():
            case fail(why): io::fatal(why)
            case ok(got): got

cl OpenCL = match OpenCL::open():
            case fail(why): io::fatal(why)
            case ok(got): got

cu Cuda = match Cuda::open():
          case fail(why): io::fatal(why)
          case ok(got): got
```

Vulkan, OpenCL, and CUDA follow the same `open` shape. The destructor ends each one. See [15-clean.md](15-clean.md).
