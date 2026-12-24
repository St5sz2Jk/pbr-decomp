// Imported from koopthekoopa/wii-ipl, libs/RVL_SDK/src/bte/bte_hcisu.c (CC0)
#include <private/bte/bte.h>

#include <decomp.h> // int

#include <private/bte/data_types.h> // UINT16
#include <private/bte/gki_target.h> // BTU_TASK

#include <private/bte/btu.h> // BTU_HCI_RCV_MBOX
#include <private/bte/gki.h>
#include <private/bte/hci.h>

tHCI_CFG *p_hcisu_cfg;
tHCI_IF *p_hcisu_if;

void bte_hcisu_send(HC_BT_HDR *p_msg, UINT16 event)
{
	p_msg->event = event;

	if (p_hcisu_if)
		(*p_hcisu_if->send)(p_msg);
	else
		GKI_freebuf(p_msg);
}

void bte_hcisu_task(int param_1)
{
	if (p_hcisu_if)
	{
		if (p_hcisu_if->init)
			(*p_hcisu_if->init)(2, 1, 0x800);

		if (p_hcisu_if->open)
			(*p_hcisu_if->open)(p_hcisu_cfg);
	}
}

void bte_hcisu_close(void)
{
	if (p_hcisu_if)
	{
		if (p_hcisu_if->close)
			(*p_hcisu_if->close)();
	}
}

void bta_ci_hci_msg_handler(void *p_data)
{
	HC_BT_HDR *p_msg = p_data;

	GKI_send_msg(BTU_TASK, BTU_HCI_RCV_MBOX, p_msg);
}
