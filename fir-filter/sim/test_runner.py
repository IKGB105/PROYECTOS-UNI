from cocotb_tools.runner import get_runner
runner = get_runner("verilator")
runner.build(sources=["../rtl/fir_filter.v"], hdl_toplevel="fir_filter") #  — la ruta en sources tiene que apuntar a fir_filter.v, pensá cuál es la ruta relativa correcta desde sim/ hacia rtl/.
runner.test(hdl_toplevel="fir_filter", test_module="test_fir") # — asumiendo que vas a nombrar tu testbench test_fir.py.