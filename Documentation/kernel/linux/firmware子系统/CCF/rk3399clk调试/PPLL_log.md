## clk_mux_determine_rate

```log
[    0.000000]  clk_mux_determine_rate+0x38/0x60
[    0.000000]  clk_core_determine_round_nolock+0x60/0xe0
[    0.000000]  clk_core_round_rate_nolock+0x44/0xd4
[    0.000000]  clk_core_set_rate_nolock+0x5c/0x27c
[    0.000000]  clk_set_rate+0x38/0x150
[    0.000000]  of_clk_set_defaults+0x270/0x3d0
[    0.000000]  of_clk_add_provider+0x98/0x110
[    0.000000]  rockchip_clk_of_add_provider+0x1c/0x50
[    0.000000]  rk3399_pmu_clk_init+0xe0/0xf4
[    0.000000]  of_clk_init+0x20c/0x288
[    0.000000]  time_init+0x14/0x50
[    0.000000]  start_kernel+0x4a4/0x6ac
```

## clk_mux_set_parent

```log
[    0.000000]  clk_mux_set_parent+0x40/0x13c
[    0.000000]  rockchip_rk3399_pll_set_params+0xf8/0x160
[    0.000000]  rockchip_rk3399_pll_set_rate+0x50/0x90
[    0.000000]  clk_change_rate+0x144/0x2b4
[    0.000000]  clk_core_set_rate_nolock+0x168/0x27c
[    0.000000]  clk_set_rate+0x38/0x150
[    0.000000]  of_clk_set_defaults+0x270/0x3d0
[    0.000000]  of_clk_add_provider+0x98/0x110
[    0.000000]  rockchip_clk_of_add_provider+0x1c/0x50
[    0.000000]  rk3399_pmu_clk_init+0xe0/0xf4
[    0.000000]  of_clk_init+0x20c/0x288
[    0.000000]  time_init+0x14/0x50
[    0.000000]  start_kernel+0x4a4/0x6ac
```