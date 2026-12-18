Provides the thread locale flyer.
qor::Locale wraps a std::locale and registers itself as the
current thread's locale for the duration of its scope, so that
functions needing the locale can look it up.