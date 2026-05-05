#include <iostream>

#define SDL_MAIN_NOIMPL

#include <SDL3/SDL.h>

#define UP 0
#define DOWN 1
#define LEFT 3
#define RIGHT 4

class Platform
{
public:
    Platform(char const *title, int windowWidth, int windowHeight, int textureWidth, int textureHeight)
    {
        if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO))
        {
            std::cout << "error in initializing SDL: " << SDL_GetError() << std::endl;
            std::exit(1);
        };

        window = SDL_CreateWindow(title, windowWidth, windowHeight, SDL_WINDOW_RESIZABLE);

        renderer = SDL_CreateRenderer(window, nullptr);

        texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_TARGET, textureWidth, textureHeight);

        /* Load the .wav file from wherever the app is being run from. */

        if (!SDL_LoadWAV("./sounds/sample.wav", &spec, &wav_data, &wav_data_len))
        {
            std::cout << "couldn't load wav file: " << SDL_GetError() << std::endl;

            std::exit(1);
        }

        // /* Create our audio stream in the same format as the .wav file. It'll convert to what the audio hardware wants. */
        audioStream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);

        if (window == NULL || renderer == NULL || texture == NULL || audioStream == NULL)
        {
            std::cout << "error in constructing platform: " << SDL_GetError() << std::endl;
            std::exit(1);
        }
        SDL_PutAudioStreamData(audioStream, wav_data, wav_data_len);

        SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST); // disables blending between pixels
        SDL_ResumeAudioStreamDevice(audioStream);
    }

    ~Platform()
    {
        SDL_DestroyTexture(texture);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_DestroyAudioStream(audioStream);
        SDL_Quit();
    }

    void Update(void const *buffer, int pitch)
    {
        SDL_UpdateTexture(texture, nullptr, buffer, pitch);

        // buffer: the raw pixel data in the format of the texture.
        // pitch: the number of bytes in a row of pixel data, including padding between lines.

        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, texture, nullptr, nullptr);
        SDL_RenderPresent(renderer);

        if (SDL_GetAudioStreamAvailable(audioStream) == 0)
        {
            /* feed more data to the stream. It will queue at the end, and trickle out as the hardware needs more data. */
            SDL_PutAudioStreamData(audioStream, wav_data, wav_data_len);
        }
    }

    void PlaySound()
    {
        Uint8 *temp_wav_data = NULL;
        Uint32 temp_wav_data_len = 0;
        if (!SDL_LoadWAV("./sounds/munch-sound-effect.wav", &spec, &temp_wav_data, &temp_wav_data_len))
        {
            std::cout << "couldn't load wav file: " << SDL_GetError() << std::endl;

            std::exit(1);
        }

        // /* Create our audio stream in the same format as the .wav file. It'll convert to what the audio hardware wants. */
        SDL_AudioStream *tempStream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
        SDL_PutAudioStreamData(tempStream, temp_wav_data, temp_wav_data_len);

        SDL_ResumeAudioStreamDevice(tempStream);
    }

    void GameOverScreen()
    {
        int windowW, windowH;

        // Fixed debug font size in SDL3: 8x8 per character
        const int charDim = 8;

        const float scale = 3.0f;

        int textX = (windowW - 9 * (charDim * scale)) / (2 * scale);
        int textY = (windowH - charDim * scale) / (2 * scale);

        std::cout << textX << " " << textY << std::endl;

        SDL_GetWindowSize(window, &windowW, &windowH);

        SDL_GetWindowSize(window, &windowW, &windowH);
        SDL_SetRenderScale(renderer, 3.0f, 3.0f);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
        SDL_RenderDebugText(renderer, textX, textY, "GAME OVER");
        SDL_RenderPresent(renderer);
        SDL_SetRenderScale(renderer, 1, 1);
    }

    bool ProcessInput(uint8_t &direction)
    {
        bool quit = false;

        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_EVENT_QUIT:
            {
                quit = true;
            }
            break;

            case SDL_EVENT_KEY_DOWN:
            {
                switch (event.key.key)
                {
                case SDLK_Q:
                    quit = true;
                    break;

                case SDLK_W:
                case SDLK_UP:
                    direction = UP;
                    break;

                case SDLK_S:
                case SDLK_DOWN:
                    direction = DOWN;
                    break;

                case SDLK_A:
                case SDLK_LEFT:
                    direction = LEFT;
                    break;

                case SDLK_D:
                case SDLK_RIGHT:
                    direction = RIGHT;
                    break;
                }
            }
            break;
            }
        }
        return quit;
    }

private:
    SDL_Window *window{};
    SDL_Renderer *renderer{};
    SDL_Texture *texture{};
    SDL_AudioStream *audioStream{};
    SDL_AudioSpec spec;
    Uint8 *wav_data = NULL;
    Uint32 wav_data_len = 0;
};