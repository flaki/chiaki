// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL

#include <munit.h>

#include <chiaki/discovery.h>

#include "test_log.h"

#ifdef _WIN32
#include <ws2tcpip.h>
#else
#include <netinet/in.h>
#include <unistd.h>
#endif

static bool family_supported(int family)
{
	chiaki_socket_t s = socket(family, SOCK_DGRAM, IPPROTO_UDP);
	if(CHIAKI_SOCKET_IS_INVALID(s))
		return false;
	CHIAKI_SOCKET_CLOSE(s);
	return true;
}

static MunitResult test_discovery_init_family(const MunitParameter params[], void *user)
{
	int family = strcmp(munit_parameters_get(params, "family"), "inet6") == 0 ? AF_INET6 : AF_INET;
	if(!family_supported(family))
		return MUNIT_SKIP;

	ChiakiDiscovery discovery;
	ChiakiErrorCode err = chiaki_discovery_init(&discovery, get_test_log(), (sa_family_t)family);
	munit_assert_int(err, ==, CHIAKI_ERR_SUCCESS);
	munit_assert_int(((struct sockaddr *)&discovery.local_addr)->sa_family, ==, family);

	// The socket must actually have been created for (and bound in) the requested family
	struct sockaddr_storage bound;
	socklen_t bound_len = sizeof(bound);
	munit_assert_int(getsockname(discovery.socket, (struct sockaddr *)&bound, &bound_len), ==, 0);
	munit_assert_int(bound.ss_family, ==, family);

	chiaki_discovery_fini(&discovery);
	return MUNIT_OK;
}

static char *family_params[] = {
	"inet", "inet6", NULL
};

static MunitParameterEnum params[] = {
	{ "family", family_params },
	{ NULL, NULL }
};

MunitTest tests_discovery[] = {
	{
		"/init_family",
		test_discovery_init_family,
		NULL,
		NULL,
		MUNIT_TEST_OPTION_NONE,
		params
	},
	{ NULL, NULL, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL }
};
