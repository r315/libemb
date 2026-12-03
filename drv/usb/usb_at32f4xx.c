#include "usb_at32f4xx.h"

/**
 * @brief  set the host assignment address
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @param  address: host assignment address
 * @retval none
 */
void usb_set_address(otg_global_type *usbx, uint8_t address)
{
    OTG_DEVICE(usbx)->dcfg_bit.devaddr = address;
}

/**
 * @brief  connect usb device by enable pull-up
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @retval none
 */
void usb_connect(otg_global_type *usbx, FunctionalState state)
{
    /* D+ 1.5k pull-up enable */
    OTG_DEVICE(usbx)->dctl_bit.sftdiscon = !state;
}

/**
 * @brief  usb suspend status get
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @retval usb suspend status
 */
uint8_t usb_suspend_status_get(otg_global_type *usbx)
{
    return OTG_DEVICE(usbx)->dsts_bit.suspsts;
}

/**
 * @brief  usb remote wakeup clear
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @retval none
 */
void usb_remote_wkup(otg_global_type *usbx, FunctionalState state)
{
    OTG_DEVICE(usbx)->dctl_bit.rwkupsig = state;
}

/**
 * @brief  get all out endpoint interrupt bits
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @retval out endpoint interrupt bits
 */
uint32_t usb_get_all_out_interrupt(otg_global_type *usbx)
{
    uint32_t intsts = OTG_DEVICE(usbx)->daint;
    return ((intsts & (OTG_DEVICE(usbx)->daintmsk)) >> 16);
}

/**
 * @brief  get all in endpoint interrupt bits
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @retval in endpoint interrupt bits
 */
uint32_t usb_get_all_in_interrupt(otg_global_type *usbx)
{
    uint32_t intsts = OTG_DEVICE(usbx)->daint;
    return ((intsts & (OTG_DEVICE(usbx)->daintmsk)) & 0xFFFF);
}

/**
 * @brief  open usb endpoint
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @param  ept_info: endpoint information structure
 * @retval none
 */
void usb_ept_open(otg_global_type *usbx, usb_ept_info *ept_info)
{
    uint8_t mps = USB_EPT0_MPS_64;
    if (ept_info->eptn == USB_EPT0)
    {
        if (ept_info->maxpacket == 0x40)
        {
            mps = USB_EPT0_MPS_64;
        }
        else if (ept_info->maxpacket == 0x20)
        {
            mps = USB_EPT0_MPS_32;
        }
        else if (ept_info->maxpacket == 0x10)
        {
            mps = USB_EPT0_MPS_16;
        }
        else if (ept_info->maxpacket == 0x08)
        {
            mps = USB_EPT0_MPS_8;
        }
    }
    /* endpoint direction is in */
    if (ept_info->inout == EPT_DIR_IN)
    {
        OTG_DEVICE(usbx)->daintmsk |= 1 << ept_info->eptn;
        if (ept_info->eptn == USB_EPT0)
        {
            USB_INEPT(usbx, ept_info->eptn)->diepctl_bit.mps = mps;
        }
        else
        {
            USB_INEPT(usbx, ept_info->eptn)->diepctl_bit.mps = ept_info->maxpacket;
        }
        USB_INEPT(usbx, ept_info->eptn)->diepctl_bit.eptype = ept_info->trans_type;
        USB_INEPT(usbx, ept_info->eptn)->diepctl_bit.txfnum = ept_info->eptn;
        USB_INEPT(usbx, ept_info->eptn)->diepctl_bit.setd0pid = ENABLE;
        USB_INEPT(usbx, ept_info->eptn)->diepctl_bit.usbacept = ENABLE;
    }
    /* endpoint direction is out */
    else
    {
        OTG_DEVICE(usbx)->daintmsk |= (1 << ept_info->eptn) << 16;
        if (ept_info->eptn == USB_EPT0)
        {
            USB_OUTEPT(usbx, ept_info->eptn)->doepctl_bit.mps = mps;
        }
        else
        {
            USB_OUTEPT(usbx, ept_info->eptn)->doepctl_bit.mps = ept_info->maxpacket;
        }
        USB_OUTEPT(usbx, ept_info->eptn)->doepctl_bit.eptype = ept_info->trans_type;
        USB_OUTEPT(usbx, ept_info->eptn)->doepctl_bit.setd0pid = ENABLE;
        USB_OUTEPT(usbx, ept_info->eptn)->doepctl_bit.usbacept = ENABLE;
    }
}

/**
 * @brief  close usb endpoint
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @param  ept_info: endpoint information structure
 * @retval none
 */
void usb_ept_close(otg_global_type *usbx, usb_ept_info *ept_info)
{
    if (ept_info->inout == EPT_DIR_IN)
    {
        OTG_DEVICE(usbx)->daintmsk &= ~(1 << ept_info->eptn);
        USB_INEPT(usbx, ept_info->eptn)->diepctl_bit.usbacept = DISABLE;
    }
    else
    {
        OTG_DEVICE(usbx)->daintmsk &= ~((1 << ept_info->eptn) << 16);
        USB_OUTEPT(usbx, ept_info->eptn)->doepctl_bit.usbacept = DISABLE;
    }
}

/**
 * @brief  set endpoint tx or rx status to stall
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @param  ept_info: endpoint information structure
 * @retval none
 */
void usb_ept_stall(otg_global_type *usbx, usb_ept_info *ept_info)
{
    if (ept_info->inout == EPT_DIR_IN)
    {
        if (USB_INEPT(usbx, ept_info->eptn)->diepctl_bit.eptena == RESET)
        {
            USB_INEPT(usbx, ept_info->eptn)->diepctl_bit.eptdis = DISABLE;
        }
        USB_INEPT(usbx, ept_info->eptn)->diepctl_bit.stall = SET;
    }
    else
    {
        if (USB_OUTEPT(usbx, ept_info->eptn)->doepctl_bit.eptena == RESET)
        {
            USB_OUTEPT(usbx, ept_info->eptn)->doepctl_bit.eptdis = DISABLE;
        }
        USB_OUTEPT(usbx, ept_info->eptn)->doepctl_bit.stall = ENABLE;
    }
}

/**
 * @brief  clear endpoint tx or rx status to stall
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @param  ept_info: endpoint information structure
 * @retval none
 */
void usb_ept_clear_stall(otg_global_type *usbx, usb_ept_info *ept_info)
{
    if (ept_info->inout == EPT_DIR_IN)
    {
        USB_INEPT(usbx, ept_info->eptn)->diepctl_bit.stall = DISABLE;
        if (ept_info->trans_type == EPT_INT_TYPE || ept_info->trans_type == EPT_BULK_TYPE)
        {
            USB_INEPT(usbx, ept_info->eptn)->diepctl_bit.setd0pid = ENABLE;
        }
    }
    else
    {
        USB_OUTEPT(usbx, ept_info->eptn)->doepctl_bit.stall = DISABLE;
        if (ept_info->trans_type == EPT_INT_TYPE || ept_info->trans_type == EPT_BULK_TYPE)
        {
            USB_OUTEPT(usbx, ept_info->eptn)->doepctl_bit.setd0pid = ENABLE;
        }
    }
}

/**
 * @brief  clear out endpoint interrupt flag
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @param  eptn: endpoint number
 * @retval flag: interrupt flag
 *         this parameter can be any combination of the following values:
 *         - USB_OTG_DOEPINT_XFERC_FLAG
 *         - USB_OTG_DOEPINT_EPTDISD_FLAG
 *         - USB_OTG_DOEPINT_SETUP_FLAG
 *         - USB_OTG_DOEPINT_OTEPDIS_FLAG
 *         - USB_OTG_DOEPINT_B2BSTUP_FLAG
 */
void usb_ept_out_clear(otg_global_type *usbx, uint32_t eptn, uint32_t flag)
{
    USB_OUTEPT(usbx, eptn)->doepint = flag;
}

/**
 * @brief  clear in endpoint interrupt flag
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @param  eptn: endpoint number
 * @retval flag: interrupt flag
 *         this parameter can be any combination of the following values:
 *         - USB_OTG_DIEPINT_XFERC_FLAG
 *         - USB_OTG_DIEPINT_EPTDISD_FLAG
 *         - USB_OTG_DIEPINT_TMROC_FLAG
 *         - USB_OTG_DIEPINT_INTTXFE_FLAG
 *         - USB_OTG_DIEPINT_INEPNE_FLAG
 *         - USB_OTG_DIEPINT_TXFE_FLAG
 */
void usb_ept_in_clear(otg_global_type *usbx, uint32_t eptn, uint32_t flag)
{
    USB_INEPT(usbx, eptn)->diepint = flag;
}

/**
 * @brief  get out endpoint interrupt flag
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @param  eptn: endpoint number
 * @retval out endpoint interrupt flags
 */
uint32_t usb_ept_out_interrupt(otg_global_type *usbx, uint32_t eptn)
{
    uint32_t intsts = USB_OUTEPT(usbx, eptn)->doepint;
    return (intsts & (OTG_DEVICE(usbx)->doepmsk));
}

/**
 * @brief  get in endpoint interrupt flag
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @param  eptn: endpoint number
 * @retval in endpoint intterupt flags
 */
uint32_t usb_ept_in_interrupt(otg_global_type *usbx, uint32_t eptn)
{
    uint32_t intsts, mask1, mask2;
    mask1 = OTG_DEVICE(usbx)->diepmsk;
    mask2 = OTG_DEVICE(usbx)->diepempmsk;
    mask1 |= ((mask2 >> eptn) & 0x1) << 7;
    intsts = USB_INEPT(usbx, eptn)->diepint & mask1;
    return intsts;
}

/**
 * @brief  enable endpoint 0 out
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @retval none
 */
void usb_ept0_start(otg_global_type *usbx)
{
    otg_eptout_type *usb_outept = USB_OUTEPT(usbx, 0);
    usb_outept->doeptsiz = 0;
    usb_outept->doeptsiz_bit.pktcnt = 1;
    usb_outept->doeptsiz_bit.xfersize = 24;
    usb_outept->doeptsiz_bit.rxdpid_setupcnt = 3;
}

/**
 * @brief  endpoint 0 start setup
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @retval none
 */
void usb_ept0_setup(otg_global_type *usbx)
{
    USB_INEPT(usbx, 0)->diepctl_bit.mps = 0;
    OTG_DEVICE(usbx)->dctl_bit.cgnpinak = DISABLE;
}

/**
 * @brief  usb open phy clock
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @retval none
 */
void usb_phy_clk(otg_global_type *usbx, FunctionalState state)
{
    OTG_PCGCCTL(usbx)->pcgcctl_bit.stoppclk = !state;
}

/**
 * @brief  write data from user memory to usb buffer
 * @param  pusr_buf: point to user buffer
 * @param  offset_addr: endpoint tx offset address
 * @param  nbytes: number of bytes data write to usb buffer
 * @retval none
 */
void usb_packet_write(otg_global_type *usbx, const uint8_t *pusr_buf, uint16_t num, uint16_t nbytes)
{
    uint32_t n_index;
    uint32_t nhbytes = (nbytes + 3) / 4;
    uint32_t *pbuf = (uint32_t *)pusr_buf;
    for (n_index = 0; n_index < nhbytes; n_index++)
    {
#if defined(__ICCARM__) && (__VER__ < 7000000)
        USB_FIFO(usbx, num) = *(__packed uint32_t *)pbuf;
#else
        USB_FIFO(usbx, num) = __UNALIGNED_UINT32_READ(pbuf);
#endif
        pbuf++;
    }
}

/**
 * @brief  read data from usb buffer to user buffer
 * @param  pusr_buf: point to user buffer
 * @param  offset_addr: endpoint rx offset address
 * @param  nbytes: number of bytes data write to usb buffer
 * @retval none
 */
void usb_packet_read(otg_global_type *usbx, uint8_t *pusr_buf, uint16_t num, uint16_t nbytes)
{
    uint32_t n_index;
    uint32_t nhbytes = (nbytes + 3) / 4;
    uint32_t *pbuf = (uint32_t *)pusr_buf;
    UNUSED(num);
    for (n_index = 0; n_index < nhbytes; n_index++)
    {
#if defined(__ICCARM__) && (__VER__ < 7000000)
        *(__packed uint32_t *)pbuf = USB_FIFO(usbx, 0);
#else
        __UNALIGNED_UINT32_WRITE(pbuf, (USB_FIFO(usbx, 0)));
#endif
        pbuf++;
    }
}

/**
 * @brief  flush rx fifo
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @retval none
 */
void usb_rx_fifo_flush(otg_global_type *usbx)
{
    uint32_t timeout = 0;
    usbx->grstctl_bit.rxfflsh = ENABLE;
    while (usbx->grstctl_bit.rxfflsh == ENABLE)
    {
        if (timeout++ > 200000)
        {
            break;
        }
    }
}

/**
 * @brief  flush tx fifo
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @param  fifo_num: tx fifo num,when fifo_num=16,flush all tx fifo
 *         parameter as following values: 0-16
 * @retval none
 */
void usb_tx_fifo_flush(otg_global_type *usbx, uint32_t fifo_num)
{
    uint32_t timeout = 0;
    /* set flush fifo number */
    usbx->grstctl_bit.txfnum = fifo_num;

    /* start flush fifo */
    usbx->grstctl_bit.txfflsh = ENABLE;

    while (usbx->grstctl_bit.txfflsh == ENABLE)
    {
        if (timeout++ > 200000)
        {
            break;
        }
    }
}

/**
 * @brief  usb set rx fifo size
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @param  size: rx fifo size
 * @retval none
 */
void usb_rx_fifo_set(otg_global_type *usbx, uint16_t size)
{
    usbx->grxfsiz = size;
}

/**
 * @brief  usb set tx fifo size
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @param  txfifo: the fifo number
 * @param  size: tx fifo size
 * @retval none
 */
void usb_tx_fifo_set(otg_global_type *usbx, uint8_t txfifo, uint16_t size)
{
    uint8_t i_index = 0;
    uint32_t offset = 0;

    offset = usbx->grxfsiz;
    if (txfifo == 0)
    {
        usbx->gnptxfsiz_ept0tx = offset | (size << 16);
    }
    else
    {
        offset += usbx->gnptxfsiz_ept0tx_bit.nptxfdep;
        for (i_index = 0; i_index < (txfifo - 1); i_index++)
        {
            offset += usbx->dieptxfn_bit[i_index].ineptxfdep;
        }
        usbx->dieptxfn[txfifo - 1] = offset | (size << 16);
    }
}

/**
 * @brief  usb global interrupt disable
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @retval none
 */
void usb_interrupt(otg_global_type *usbx, FunctionalState state)
{
    usbx->gahbcfg_bit.glbintmsk = state;
}

/**
 * @brief  usb global initialization
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @retval none
 */
void usb_global_init(otg_global_type *usbx)
{
    /* reset otg moudle */
    usb_global_reset(usbx);
    /* exit power down mode */
    usbx->gccfg_bit.pwrdown = ENABLE;
    usbx->gccfg_bit.avalidsesen = ENABLE;
    usbx->gccfg_bit.bvalidsesen = ENABLE;
}

/**
  * @brief  set otg mode(device or host mode)
  * @param  usbx: to select the otgfs peripheral.
  *         this parameter can be one of the following values:
  *         - OTG1_GLOBAL
  *         - OTG2_GLOBAL
  * @param  mode:
            this parameter can be one of the following values:
  *         - OTG_DEVICE_MODE
  *         - OTG_HOST_MODE
  *         - OTG_DRD_MODE
  * @retval none
  */
void usb_global_set_mode(otg_global_type *usbx, uint32_t mode)
{
    /* set otg to device mode */
    if (mode == OTG_DEVICE_MODE)
    {
        usbx->gusbcfg_bit.fhstmode = DISABLE;
        usbx->gusbcfg_bit.fdevmode = ENABLE;
    }

    /* set otg to host mode */
    if (mode == OTG_HOST_MODE)
    {
        usbx->gusbcfg_bit.fdevmode = DISABLE;
        usbx->gusbcfg_bit.fhstmode = ENABLE;
    }

    /* set otg to default mode */
    if (mode == OTG_DRD_MODE)
    {
        usbx->gusbcfg_bit.fdevmode = DISABLE;
        usbx->gusbcfg_bit.fhstmode = DISABLE;
    }
}

/**
 * @brief  usb global core soft reset
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @retval error status
 */
ErrorStatus usb_global_reset(otg_global_type *usbx)
{
    uint32_t timeout = 0;
    while (usbx->grstctl_bit.ahbidle == RESET)
    {
        if (timeout++ > 200000)
        {
            break;
        }
    }
    timeout = 0;
    usbx->grstctl_bit.csftrst = ENABLE;
    while (usbx->grstctl_bit.csftrst == SET)
    {
        if (timeout++ > 200000)
        {
            break;
        }
    }
    return SUCCESS;
}

/**
 * @brief  usb global select usb core (otg1 or otg2).
 * @param  usb_id: select otg1 or otg2
 *         this parameter can be one of the following values:
 *         - USB_OTG1_ID
 *         - USB_OTG2_ID
 * @retval usb global register type pointer
 */
otg_global_type *usb_global_select_core(uint8_t usb_id)
{
    (void)usb_id;
    return OTG1_GLOBAL;
}

/**
 * @brief  usb interrupt mask enable
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @param  interrupt:
 *         this parameter can be any combination of the following values:
 *         - USB_OTG_MODEMIS_INT
 *         - USB_OTG_OTGINT_INT
 *         - USB_OTG_SOF_INT
 *         - USB_OTG_RXFLVL_INT
 *         - USB_OTG_NPTXFEMP_INT
 *         - USB_OTG_GINNAKEFF_INT
 *         - USB_OTG_GOUTNAKEFF_INT
 *         - USB_OTG_ERLYSUSP_INT
 *         - USB_OTG_USBSUSP_INT
 *         - USB_OTG_USBRST_INT
 *         - USB_OTG_ENUMDONE_INT
 *         - USB_OTG_ISOOUTDROP_INT
 *         - USB_OTG_IEPT_INT
 *         - USB_OTG_OEPT_INT
 *         - USB_OTG_INCOMISOIN_INT
 *         - USB_OTG_INCOMPIP_INCOMPISOOUT_INT
 *         - USB_OTG_PRT_INT
 *         - USB_OTG_HCH_INT
 *         - USB_OTG_PTXFEMP_INT
 *         - USB_OTG_CONIDSCHG_INT
 *         - USB_OTG_DISCON_INT
 *         - USB_OTG_WKUP_INT
 * @param  new_state: TRUE or FALSE
 * @retval none
 */
void usb_global_interrupt_enable(otg_global_type *usbx, uint16_t interrupt, FunctionalState new_state)
{
    if (new_state == ENABLE)
    {
        usbx->gintmsk |= interrupt;
    }
    else
    {
        usbx->gintmsk &= ~interrupt;
    }
}

/**
 * @brief  get all global core interrupt flag
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @retval intterupt flag
 */
uint32_t usb_global_get_all_interrupt(otg_global_type *usbx)
{
    uint32_t intsts = usbx->gintsts;
    return intsts & usbx->gintmsk;
}

/**
 * @brief  clear the global interrupt flag
 * @param  usbx: to select the otgfs peripheral.
 *         this parameter can be one of the following values:
 *         - OTG1_GLOBAL
 *         - OTG2_GLOBAL
 * @param  flag: interrupt flag
 *         this parameter can be any combination of the following values:
 *         - USB_OTG_MODEMIS_FLAG
 *         - USB_OTG_OTGINT_FLAG
 *         - USB_OTG_SOF_FLAG
 *         - USB_OTG_RXFLVL_FLAG
 *         - USB_OTG_NPTXFEMP_FLAG
 *         - USB_OTG_GINNAKEFF_FLAG
 *         - USB_OTG_GOUTNAKEFF_FLAG
 *         - USB_OTG_ERLYSUSP_FLAG
 *         - USB_OTG_USBSUSP_FLAG
 *         - USB_OTG_USBRST_FLAG
 *         - USB_OTG_ENUMDONE_FLAG
 *         - USB_OTG_ISOOUTDROP_FLAG
 *         - USB_OTG_EOPF_FLAG
 *         - USB_OTG_IEPT_FLAG
 *         - USB_OTG_OEPT_FLAG
 *         - USB_OTG_INCOMISOIN_FLAG
 *         - USB_OTG_INCOMPIP_INCOMPISOOUT_FLAG
 *         - USB_OTG_PRT_FLAG
 *         - USB_OTG_HCH_FLAG
 *         - USB_OTG_PTXFEMP_FLAG
 *         - USB_OTG_CONIDSCHG_FLAG
 *         - USB_OTG_DISCON_FLAG
 *         - USB_OTG_WKUP_FLAG
 * @retval none
 */
void usb_global_clear_interrupt(otg_global_type *usbx, uint32_t flag)
{
    usbx->gintsts = flag;
}
