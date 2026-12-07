
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Mvc\Model\Hydration;

use ReflectionClass;
use ReflectionProperty;

class GetProtectedProperties
{
    /**
     * Per-process cache of declared protected model properties as
     * [class name => [property name => ReflectionProperty]], used during
     * hydration - see getProtectedProperties()
     *
     * @var array
     *
     * @phpstan-var array<class-string, array<string, \ReflectionProperty>>
     */
    private static protectedPropertiesCache = [];

    /**
     * Returns the declared protected properties of a class (including
     * inherited ones) as [property name => ReflectionProperty], cached per
     * class.
     *
     * Hydration\CloneResult is not in the Model class hierarchy. A direct
     * write of a protected property from there falls back to __set(), which
     * invokes a possible setter - or throws for a property without one.
     * Writing through ReflectionProperty stores the raw value instead.
     *
     * @see https://github.com/phalcon/cphalcon/issues/17834
     *
     * @phpstan-param class-string $className
     */
    public static function getProtectedProperties(string className) -> array
    {
        var cache, protectedProperties, reflection, reflectionProperties,
            reflectionProperty;

        let cache = self::protectedPropertiesCache;

        if !isset cache[className] {
            let protectedProperties  = [];
            let reflection           = new ReflectionClass(className);
            let reflectionProperties = reflection->getProperties(ReflectionProperty::IS_PROTECTED);

            for reflectionProperty in reflectionProperties {
                if reflectionProperty->isStatic() {
                    continue;
                }

                let protectedProperties[reflectionProperty->getName()] = reflectionProperty;
            }

            let cache[className]               = protectedProperties,
                self::protectedPropertiesCache = cache;
        }

        return cache[className];
    }
}
