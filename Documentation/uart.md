# UART 

UART (Universal Asynchronous Reciever/Transmitter) is a two pin prototcol used to transfer data 
between two or more embedded devices.

The RV2 has the following UART nodes described in the dts file:
```
uart0: serial@d4017000 {
			compatible = "ky,pxa-uart";
			reg = <0x0 0xd4017000 0x0 0x100>;
			interrupt-parent = <&intc>;
			interrupts = <42>;
			clocks = <&ccu CLK_UART1>, <&ccu CLK_SLOW_UART>;
			clock-names = "func", "gate";
			clk-fpga = <14750000>;
			resets = <&reset RESET_UART1>;
			power-domains = <&power X1_PMU_BUS_PWR_DOMAIN>;
			clk,pm-runtime,no-sleep;
			cpuidle,pm-runtime,sleep;
			dmas = <&pdma0 DMA_UART0_RX 1
				&pdma0 DMA_UART0_TX 1>;
			dma-names = "rx", "tx";
			interconnects = <&dram_range4>;
			interconnect-names = "dma-mem";
			reg-shift = <2>;
			reg-io-width = <4>;
			status = "ok";
		};

uart2: uart@d4017100 {
			compatible = "ky,pxa-uart";
			reg = <0x0 0xd4017100 0x0 0x100>;
			interrupt-parent = <&intc>;
			interrupts = <43>;
			clocks = <&ccu CLK_UART2>, <&ccu CLK_SLOW_UART>;
			clock-names = "func", "gate";
			clk-fpga = <14750000>;
			resets = <&reset RESET_UART2>;
			power-domains = <&power X1_PMU_BUS_PWR_DOMAIN>;
			clk,pm-runtime,no-sleep;
			cpuidle,pm-runtime,sleep;
			interconnects = <&dram_range4>;
			interconnect-names = "dma-mem";
			status = "disabled";
		};

uart3: uart@d4017200 {
			compatible = "ky,pxa-uart";
			reg = <0x0 0xd4017200 0x0 0x100>;
			interrupt-parent = <&intc>;
			interrupts = <45>;
			clocks = <&ccu CLK_UART3>, <&ccu CLK_SLOW_UART>;
			clock-names = "func", "gate";
			clk-fpga = <14750000>;
			resets = <&reset RESET_UART3>;
			power-domains = <&power X1_PMU_BUS_PWR_DOMAIN>;
			clk,pm-runtime,no-sleep;
			cpuidle,pm-runtime,sleep;
			interconnects = <&dram_range4>;
			interconnect-names = "dma-mem";
			status = "disabled";
		};

uart4: uart@d4017300 {
			compatible = "ky,pxa-uart";
			interrupt-parent = <&intc>;
			reg = <0x0 0xd4017300 0x0 0x100>;
			interrupts = <46>;
			clocks = <&ccu CLK_UART4>, <&ccu CLK_SLOW_UART>;
			clock-names = "func", "gate";
			clk-fpga = <14750000>;
			resets = <&reset RESET_UART4>;
			power-domains = <&power X1_PMU_BUS_PWR_DOMAIN>;
			clk,pm-runtime,no-sleep;
			cpuidle,pm-runtime,sleep;
			interconnects = <&dram_range4>;
			interconnect-names = "dma-mem";
			status = "disabled";
		};

uart5: uart@d4017400 {
			compatible = "ky,pxa-uart";
			interrupt-parent = <&intc>;
			reg = <0x0 0xd4017400 0x0 0x100>;
			interrupts = <47>;
			clocks = <&ccu CLK_UART5>, <&ccu CLK_SLOW_UART>;
			clock-names = "func", "gate";
			clk-fpga = <14750000>;
			resets = <&reset RESET_UART5>;
			power-domains = <&power X1_PMU_BUS_PWR_DOMAIN>;
			clk,pm-runtime,no-sleep;
			cpuidle,pm-runtime,sleep;
			interconnects = <&dram_range4>;
			interconnect-names = "dma-mem";
			status = "disabled";
		};

uart6: uart@d4017500 {
			compatible = "ky,pxa-uart";
			interrupt-parent = <&intc>;
			reg = <0x0 0xd4017500 0x0 0x100>;
			interrupts = <48>;
			clocks = <&ccu CLK_UART6>, <&ccu CLK_SLOW_UART>;
			clock-names = "func", "gate";
			clk-fpga = <14750000>;
			resets = <&reset RESET_UART6>;
			power-domains = <&power X1_PMU_BUS_PWR_DOMAIN>;
			clk,pm-runtime,no-sleep;
			cpuidle,pm-runtime,sleep;
			interconnects = <&dram_range4>;
			interconnect-names = "dma-mem";
			status = "disabled";
		};

uart7: uart@d4017600 {
			compatible = "ky,pxa-uart";
			interrupt-parent = <&intc>;
			reg = <0x0 0xd4017600 0x0 0x100>;
			interrupts = <49>;
			clocks = <&ccu CLK_UART7>, <&ccu CLK_SLOW_UART>;
			clock-names = "func", "gate";
			clk-fpga = <14750000>;
			resets = <&reset RESET_UART7>;
			power-domains = <&power X1_PMU_BUS_PWR_DOMAIN>;
			clk,pm-runtime,no-sleep;
			cpuidle,pm-runtime,sleep;
			interconnects = <&dram_range4>;
			interconnect-names = "dma-mem";
			status = "disabled";
		};

uart8: uart@d4017700 {
			compatible = "ky,pxa-uart";
			interrupt-parent = <&intc>;
			reg = <0x0 0xd4017700 0x0 0x100>;
			interrupts = <50>;
			clocks = <&ccu CLK_UART8>, <&ccu CLK_SLOW_UART>;
			clock-names = "func", "gate";
			clk-fpga = <14750000>;
			resets = <&reset RESET_UART8>;
			power-domains = <&power X1_PMU_BUS_PWR_DOMAIN>;
			clk,pm-runtime,no-sleep;
			cpuidle,pm-runtime,sleep;
			interconnects = <&dram_range4>;
			interconnect-names = "dma-mem";
			status = "disabled";
		};

uart9: uart@d4017800 {
			compatible = "ky,pxa-uart";
			interrupt-parent = <&intc>;
			reg = <0x0 0xd4017800 0x0 0x100>;
			interrupts = <51>;
			clocks = <&ccu CLK_UART9>, <&ccu CLK_SLOW_UART>;
			clock-names = "func", "gate";
			clk-fpga = <14750000>;
			resets = <&reset RESET_UART9>;
			power-domains = <&power X1_PMU_BUS_PWR_DOMAIN>;
			clk,pm-runtime,no-sleep;
			cpuidle,pm-runtime,sleep;
			interconnects = <&dram_range4>;
			interconnect-names = "dma-mem";
			status = "disabled";
		};

```

The serial communication uart is uart0 which can be verified by looking at the chosen node:
```
chosen {
		bootargs = "earlycon=sbi console=ttyS0,115200n8 loglevel=8 swiotlb=65536 rdinit=/init";
		stdout-path = "serial0:115200n8";
	};
On boot, linux uses OpenSBI to make use of the UART, and after linux initialises properly it will use its own UART driver.
```


