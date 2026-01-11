// Use plain N-API C API to avoid dependency on node-addon-api C++ wrappers.
#include <node_api.h>
#include <assert.h>

// Helper to create a JS error and set it as pending, returning NULL
static napi_value ThrowTypeError(napi_env env, const char* msg) {
  napi_value err;
  napi_create_string_utf8(env, msg, NAPI_AUTO_LENGTH, &err);
  napi_value error;
  napi_create_error(env, NULL, err, &error);
  napi_throw(env, error);
  return NULL;
}

static napi_value Add(napi_env env, napi_callback_info info) {
  size_t argc = 2;
  napi_value argv[2];
  napi_value thisArg;
  void* data;
  napi_status status = napi_get_cb_info(env, info, &argc, argv, &thisArg, &data);
  if (status != napi_ok) return NULL;

  if (argc < 2) {
    return ThrowTypeError(env, "Expected two arguments");
  }

  napi_valuetype t0, t1;
  napi_typeof(env, argv[0], &t0);
  napi_typeof(env, argv[1], &t1);
  if (t0 != napi_number || t1 != napi_number) {
    return ThrowTypeError(env, "Expected numbers");
  }

  double a, b;
  napi_get_value_double(env, argv[0], &a);
  napi_get_value_double(env, argv[1], &b);

  napi_value result;
  napi_create_double(env, a + b, &result);
  return result;
}

static napi_value Init(napi_env env, napi_value exports) {
  napi_status status;
  napi_value fn;
  status = napi_create_function(env, "add", NAPI_AUTO_LENGTH, Add, NULL, &fn);
  assert(status == napi_ok);
  status = napi_set_named_property(env, exports, "add", fn);
  assert(status == napi_ok);
  return exports;
}

NAPI_MODULE(calc, Init)
