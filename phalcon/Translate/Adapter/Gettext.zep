
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Translate\Adapter;

use Phalcon\Contracts\Translate\TranslateTypes;
use Phalcon\Traits\Php\InfoTrait;
use Phalcon\Translate\Exception;
use Phalcon\Translate\Exceptions\LocaleNotInstalled;
use Phalcon\Translate\Exceptions\MissingGettextExtension;
use Phalcon\Translate\Exceptions\MissingRequiredParameter;
use Phalcon\Translate\InterpolatorFactory;

/**
 * Phalcon\Translate\Adapter\Gettext
 *
 * ```php
 * use Phalcon\Translate\Adapter\Gettext;
 * use Phalcon\Translate\InterpolatorFactory;
 *
 * $adapter = new Gettext(
 *     new InterpolatorFactory(),
 *     [
 *         "locale"        => "de_DE.UTF-8",
 *         "defaultDomain" => "translations",
 *         "directory"     => "/path/to/application/locales",
 *         "category"      => LC_MESSAGES,
 *     ]
 * );
 * ```
 *
 * Allows translations using gettext
 *
 * @phpstan-import-type translate_data from TranslateTypes
 * @phpstan-import-type translate_gettext_defaults from TranslateTypes
 * @phpstan-import-type translate_gettext_options from TranslateTypes
 * @phpstan-import-type translate_placeholders from TranslateTypes
 */
class Gettext extends AbstractAdapter
{
    use InfoTrait;

    protected int category = 6; // LC_ALL
    protected string defaultDomain = "messages";

    /**
     * @phpstan-var translate_data|string
     */
    protected var directory;

    protected string locale = "";

    /**
     * Gettext constructor.
     *
     * @phpstan-param translate_gettext_options $options
     *
     * @throws Exception
     * @throws LocaleNotInstalled
     * @throws MissingGettextExtension
     * @throws MissingRequiredParameter
     */
    public function __construct(
        <InterpolatorFactory> interpolator,
        array options
    ) {
        if unlikely !this->phpFunctionExists("gettext") {
            throw new MissingGettextExtension();
        }

        parent::__construct(interpolator, options);

        this->prepareOptions(options);
    }

    public function getCategory() -> int
    {
        return this->category;
    }

    public function getDefaultDomain() -> string
    {
        return this->defaultDomain;
    }

    /**
     * @phpstan-return translate_data|string
     */
    public function getDirectory() -> array | string
    {
        return this->directory;
    }

    public function getLocale() -> string
    {
        return this->locale;
    }

    /**
     * Check whether is defined a translation key in the internal array
     */
    public function has(string index) -> bool
    {
        return this->hasInDomain(textdomain(null), index);
    }

    /**
     * The plural version of gettext().
     * Some languages have more than one form for plural messages dependent on
     * the count.
     *
     * A missing key gives the singular or the plural text of the call. With
     * strict mode enabled (the `triggerError` option) it throws `KeyNotFound`.
     *
     * @phpstan-param translate_placeholders $placeholders
     *
     * @throws Exception
     */
    public function nquery(
        string msgid1,
        string msgid2,
        int count,
        array placeholders = [],
        string domain = null
    ) -> string {
        var textDomain, translation;

        let textDomain = domain;

        if !domain {
            let textDomain = textdomain(null);
        }

        let translation = "";

        if msgid1 !== "" {
            let translation = dngettext(textDomain, msgid1, msgid2, count);
        }

        if (translation === msgid1 || translation === msgid2) && !this->hasInDomain(textDomain, msgid1) {
            let translation = this->notFound(translation);
        }

        return this->replacePlaceholders(translation, placeholders);
    }

    /**
     * Returns the translation related to the given key.
     *
     * ```php
     * $translator->query("你好 %name%！", ["name" => "Phalcon"]);
     * ```
     *
     * @phpstan-param translate_placeholders $placeholders
     *
     * @throws Exception
     */
    public function query(string translateKey, array placeholders = []) -> string
    {
        var translation;

        let translation = (translateKey === "") ? "" : gettext(translateKey);

        if translation === translateKey && !this->has(translateKey) {
            let translation = this->notFound(translateKey);
        }

        return this->replacePlaceholders(translation, placeholders);
    }

    /**
     * Sets the default domain
     */
    public function resetDomain() -> string
    {
        return textdomain(this->getDefaultDomain());
    }

    /**
     * Sets the domain default to search within when calls are made to gettext()
     */
    public function setDefaultDomain(string domain) -> void
    {
        let this->defaultDomain = domain;
    }

    /**
     * Sets the path for a domain
     *
     * ```php
     * // Set the directory path
     * $gettext->setDirectory("/path/to/the/messages");
     *
     * // Set the domains and directories path
     * $gettext->setDirectory(
     *     [
     *         "messages" => "/path/to/the/messages",
     *         "another"  => "/path/to/the/another",
     *     ]
     * );
     * ```
     *
     * @phpstan-param translate_data|string $directory
     *
     * @throws MissingRequiredParameter
     */
    public function setDirectory(array | string directory) -> void
    {
        var key, value;

        if unlikely empty(directory) {
            throw new MissingRequiredParameter("directory");
        }

        let this->directory = directory;

        if typeof directory === "array" {
            for key, value in directory {
                bindtextdomain(key, value);
                bind_textdomain_codeset(key, "UTF-8");
            }
        } else {
            bindtextdomain(
                this->getDefaultDomain(),
                directory
            );
            bind_textdomain_codeset(this->getDefaultDomain(), "UTF-8");
        }
    }

    /**
     * Changes the current domain (i.e. the translation file)
     */
    public function setDomain(string domain = null) -> string
    {
        return textdomain(domain);
    }

    /**
     * Sets the locale for one category
     *
     * The locale belongs to the process and not to the object: if an
     * application has two adapters, the last one wins. The method changes only
     * the given category. The translations need `LC_MESSAGES` or `LC_ALL`. For
     * these two, the method also sets the environment variable `LANGUAGE`,
     * because gettext uses it before the locale.
     *
     * `LC_ALL` also changes numbers and dates. With a German locale,
     * `sprintf("%.2f", 1.5)` gives `1,50`.
     *
     * ```php
     * // Set the language of the messages to Dutch
     * $gettext->setLocale(LC_MESSAGES, "nl_NL");
     *
     * // Try different possible locale names for German
     * $gettext->setLocale(LC_MESSAGES, ["de_DE@euro", "de_DE", "de", "ge"]);
     * ```
     *
     * @phpstan-param array<array-key, string>|string $localeArray
     *
     * @throws LocaleNotInstalled
     * @throws MissingRequiredParameter
     */
    public function setLocale(int category, array | string localeArray) -> string
    {
        var locale, names;

        let names = localeArray;

        if typeof names === "array" {
            if unlikely empty(names) {
                throw new MissingRequiredParameter("locale");
            }

            let names = implode(", ", names);
        }

        let locale = setlocale(category, localeArray);

        if unlikely false === locale {
            throw new LocaleNotInstalled(names);
        }

        let this->locale   = locale,
            this->category = category;

        if category === constant("LC_ALL") || category === this->getMessagesCategory() {
            putenv("LANGUAGE=" . locale);
        }

        return locale;
    }

    /**
     * Gets default options
     *
     * @phpstan-return translate_gettext_defaults
     */
    protected function getOptionsDefault() -> array
    {
        return [
            "category":      this->getMessagesCategory(),
            "defaultDomain": "messages"
        ];
    }

    /**
     * Validator for constructor
     *
     * @phpstan-param translate_gettext_options $options
     */
    protected function prepareOptions(array options) -> void
    {
        if unlikely !isset options["locale"] {
            throw new MissingRequiredParameter("locale");
        }

        if unlikely empty(options["directory"]) {
            throw new MissingRequiredParameter("directory");
        }

        let options = array_merge(
            this->getOptionsDefault(),
            options
        );

        this->setLocale(options["category"], options["locale"]);
        this->setDefaultDomain(options["defaultDomain"]);
        this->setDirectory(options["directory"]);
        this->setDomain(options["defaultDomain"]);
    }

    /**
     * PHP for Windows does not have LC_MESSAGES. The value of LC_ALL is not the
     * same on each system, so the compiler must not write it into the C code.
     */
    private function getMessagesCategory() -> int
    {
        return defined("LC_MESSAGES") ? constant("LC_MESSAGES") : constant("LC_ALL");
    }

    /**
     * The translation can be the same as the key. dngettext() gives the second
     * text only when the key is not in the file. The empty key has the header
     * of the file.
     */
    private function hasInDomain(string domain, string index) -> bool
    {
        return index !== "" && dngettext(domain, index, "", 2) !== "";
    }
}
