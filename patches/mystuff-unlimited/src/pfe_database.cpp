#include <AddOns/Services/ServiceBroker.hpp>
#include <my_stuff.h>
#include <MyStuffService.h>
#include "pfe_database.h"

uint32_t PfeListSubfolders(const PfeCategory &category, uint16_t *ids) {
	uint32_t count = 0;
	if (MsGetSubfolders(MS_CLIENT_LCOBEX, ids, PFE_MAX_SUBFOLDERS * sizeof(uint16_t), count, category.type) != MsOk)
		return 0;
	return count > PFE_MAX_SUBFOLDERS ? PFE_MAX_SUBFOLDERS : count;
}

uint32_t PfeListFiles(uint16_t folder, uint16_t *ids) {
	uint32_t count = 0;
	int result = MsGetFiles(MS_CLIENT_LCOBEX, ids, PFE_MAX_FILES * sizeof(uint16_t), count, folder);
	if (result != MsOk && result != MsTruncated)
		return 0;
	return count > PFE_MAX_FILES ? PFE_MAX_FILES : count;
}

bool PfeDeleteFile(uint16_t id) {
	ServiceBroker *broker = ServiceBroker::GetBroker();
	if (!broker || !broker->IsServiceSupported(MyStuffServiceGuid))
		return false;
	ServicePtr<MyStuffService> service(broker->GetService(MyStuffServiceGuid));
	MyStuffDeleteFileInput input(nullptr, MS_CLIENT_LCOBEX, id, 1);
	return service->MyStuffDeleteFile(input) == MsOk;
}
