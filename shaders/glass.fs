#version 330 core

in vec3 FragPos;
in vec3 Normal;

out vec4 FragColor;

uniform vec3 cameraPos;
uniform samplerCube skybox;
uniform float refractionIndex;

void main()
{
    vec3 I = normalize(FragPos - cameraPos); // Вектор от камеры к фрагменту
    vec3 N = normalize(Normal);             // Нормаль фрагмента

    // Расчёт направления отражения
    vec3 reflectedDir = reflect(I, N);

    // Расчёт направления преломления (используем правильное отношение)
    float ratio = 1.0 / refractionIndex;    // Отношение индексов преломления (обычно 1.0 / стекло)
    vec3 refractedDir = refract(I, N, ratio);

    // Получаем цвета отражения и преломления
    vec3 reflectedColor = texture(skybox, reflectedDir).rgb;
    vec3 refractedColor = texture(skybox, refractedDir).rgb;

    // Расчёт коэффициента Френеля для смешивания
    float fresnel = pow(1.0 - max(dot(N, -I), 0.0), 3.0);
    fresnel = clamp(fresnel * 0.5, 0.0, 1.0);

    // Смешиваем отражение и преломление
    vec3 color = mix(refractedColor, reflectedColor, fresnel);

    // Устанавливаем цвет с альфа-каналом
    FragColor = vec4(color, 0.2); // Увеличим альфа до 0.5 для большей видимости прозрачности
}