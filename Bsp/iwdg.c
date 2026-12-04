#include "iwdg.h"

/**
  * @brief  配置独立看门狗 IWDG，超时时间设置为 20 秒
  * @note   假设LSI频率为40kHz，分频器选择256：
  *         Timeout = (Reload+1) * 256 / 40000
  *         为获得20秒：Reload = (20 * 40000 / 256) - 1 = 3124
  * @param  None
  * @retval None
  */
void IWDG_Init(void)
{
    // 开启对 IWDG_PR 和 IWDG_RLR 寄存器的写访问
    IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);
    
    // 设置预分频器为 256
    IWDG_SetPrescaler(IWDG_Prescaler_256);
    
    // 设置重装载值为 3124（超时时间约为20秒）
    IWDG_SetReload(3124);
    
    // 重装载看门狗计数器
    IWDG_ReloadCounter();
    
    // 使能看门狗
    IWDG_Enable();
}

  